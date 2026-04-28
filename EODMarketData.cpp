#include "EODMarketData.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>

using namespace std;

void* myrealloc(void* ptr, size_t newSize)
{
    if (ptr) {
        return realloc(ptr, newSize);
    }
    return malloc(newSize);
}

int write_data(void* ptr, int dataSize, int nmemb, FILE* outputStream)
{
    size_t written = fwrite(ptr, dataSize, nmemb, outputStream);
    return (int)written;
}

int write_data2(void* ptr, size_t dataSize, size_t nmemb, void* data)
{
    size_t realsize = dataSize * nmemb;
    MemoryStruct* mem = (MemoryStruct*)data;
    mem->memory = (char*)myrealloc(mem->memory, mem->size + realsize + 1);
    if (mem->memory) {
        memcpy(&(mem->memory[mem->size]), ptr, realsize);
        mem->size += realsize;
        mem->memory[mem->size] = 0;
    }
    return (int)realsize;
}

string EODMarketData::read_api_token(const string& filename) const
{
    ifstream fin(filename);
    string token;
    if (fin.is_open()) {
        getline(fin, token);
        fin.close();
    }
    else {
        throw runtime_error("Failed to open API token file: " + filename);
    }
    return token;
}

void EODMarketData::load_symbols()
{
    ifstream fin(symbol_file);
    if (!fin.is_open()) {
        throw runtime_error("Failed to open symbol file: " + symbol_file);
    }

    string line;
    getline(fin, line); // skip header
    string symbol;
    while (getline(fin, line)) {
        stringstream sin(line);
        getline(sin, symbol, ',');
        if (symbol != "MSFT") {
            continue;  // Filter to only MSFT for this quiz.
        }
        if (!symbol.empty()) {
            symbol_list.push_back(symbol);
        }
    }
}

string EODMarketData::build_request_url(const string& symbol) const
{
    return url_common + symbol + ".US?from=" + start_date + "&to=" + end_date + "&api_token=" + api_token + "&period=d";
}

void EODMarketData::set_common_curl_options(const string& requestUrl)
{
    curl_easy_setopt(handle, CURLOPT_URL, requestUrl.c_str());
    curl_easy_setopt(handle, CURLOPT_USERAGENT, "Mozilla/5.0 (Windows NT 10.0; Win64; x64; rv:74.0) Gecko/20100101 Firefox/74.0");
    // 1L means enable certificate verification.
    curl_easy_setopt(handle, CURLOPT_SSL_VERIFYPEER, 1L);
    // 2L means verify that the certificate's name matches the host.
    curl_easy_setopt(handle, CURLOPT_SSL_VERIFYHOST, 2L);
}

void EODMarketData::fetch_data_to_file(const string& symbol)
{
    FILE* fp = fopen(result_file.c_str(), "ab");
    if (!fp) {
        throw runtime_error("Failed to open results file.");
    }

    set_common_curl_options(build_request_url(symbol));

    fprintf(fp, "%s\n", symbol.c_str());
    curl_easy_setopt(handle, CURLOPT_WRITEFUNCTION, write_data);
    curl_easy_setopt(handle, CURLOPT_WRITEDATA, fp);

    CURLcode status = curl_easy_perform(handle);
    fprintf(fp, "%c", '\n');
    fclose(fp);

    if (status != CURLE_OK) {
        throw runtime_error(string("curl_easy_perform() failed: ") + curl_easy_strerror(status));
    }
}

void EODMarketData::fetch_data_to_memory(const string& symbol)
{
    MemoryStruct data;

    set_common_curl_options(build_request_url(symbol));

    curl_easy_setopt(handle, CURLOPT_WRITEFUNCTION, write_data2);
    curl_easy_setopt(handle, CURLOPT_WRITEDATA, (void*)&data);
    CURLcode status = curl_easy_perform(handle);
    if (status != CURLE_OK) {
        free(data.memory);
        throw runtime_error(string("curl_easy_perform() failed: ") + curl_easy_strerror(status));
    }

    parse_data(symbol, data.memory);
    free(data.memory);
}

void EODMarketData::parse_data(const string& symbol, const char* rawData)
{
    if (!rawData) {
        return;
    }

    stringstream sData;
    sData.str(rawData);
    string sValue, sDate;
    double dValue = 0;
    string line;

    const string targetStart = "2026-03-01";
    const string targetEnd   = "2026-03-31";
    double minOpen = 10000.0;
    double maxClose = -1.0;
    string minOpenDate, maxCloseDate;

    // cout << symbol << endl;
    while (getline(sData, line)) {
        if (line.empty()) {
            continue;
        }

        if (!(line[0] >= '0' && line[0] <= '9')) {
            continue;
        }

        // Date from front
        sDate = line.substr(0, line.find_first_of(','));

        // Filter to target window
        if (sDate < targetStart || sDate > targetEnd) {
            continue;
        }

        // Open from front (2nd field)
        string sOpen = line.substr(line.find_first_of(',') + 1);
        sOpen = sOpen.substr(0, sOpen.find_first_of(','));
        dValue = strtod(sOpen.c_str(), NULL);

        if (dValue < minOpen) {
            minOpen = dValue;
            minOpenDate = sDate;
        }

        // Close from back: strip Volume, strip Adjusted_close, then Close is last
        string temp = line;
        temp.erase(temp.find_last_of(','));  // remove ,Volume
        temp.erase(temp.find_last_of(','));  // remove ,Adjusted_close
        sValue = temp.substr(temp.find_last_of(',') + 1);  // Close
        double dValue = strtod(sValue.c_str(), NULL);

        if (dValue > maxClose) {
            maxClose = dValue;
            maxCloseDate = sDate;
        }
    }
    
    cout << "Symbol=" << symbol << endl;
    cout << "sMinOpenDate=" << minOpenDate << ", dMinOpenPrice=" << fixed << setprecision(3) << minOpen << endl;
    cout << "sMaxCloseDate=" << maxCloseDate << ", dMaxClosePrice=" << fixed << setprecision(3) << maxClose << endl;
    
}

EODMarketData::EODMarketData(const string& symbolFile_,
                             const string& apiTokenFile_,
                             const string& resultFile_,
                             const string& startDate_,
                             const string& endDate_)
    : symbol_file(symbolFile_),
      api_token_file(apiTokenFile_),
      result_file(resultFile_),
      url_common("https://eodhistoricaldata.com/api/eod/"),
      start_date(startDate_),
      end_date(endDate_),
      handle(NULL)
{
    load_symbols();
    api_token = read_api_token(api_token_file);

    curl_global_init(CURL_GLOBAL_ALL);
    handle = curl_easy_init();
    if (!handle) {
        curl_global_cleanup();
        throw runtime_error("Curl init failed!");
    }
}

EODMarketData::~EODMarketData()
{
    if (handle) {
        curl_easy_cleanup(handle);
        handle = NULL;
    }
    curl_global_cleanup();
}

void EODMarketData::run_for_learning()
{
    // Start with a clean output file, then append each symbol's response.
    FILE* fp = fopen(result_file.c_str(), "wb");
    if (!fp) {
        throw runtime_error("Failed to initialize results file.");
    }
    fclose(fp);

    for (const auto& symbol : symbol_list) {
        cout << "Fetching " << symbol << "..." << endl;
        fetch_data_to_file(symbol);
    }
}

void EODMarketData::run_for_efficency()
{
    for (const auto& symbol : symbol_list) 
        fetch_data_to_memory(symbol);

}
