#ifndef EOD_MARKET_DATA_H
#define EOD_MARKET_DATA_H

#include <string>
#include <vector>
#include "curl/curl.h"

const char* const cIWV3000SymbolFile = "iShares-Russell-3000-ETF_fund.csv";

struct MemoryStruct {
    char* memory;
    size_t size;

    MemoryStruct() : memory(NULL), size(0) {}
};

void* myrealloc(void* ptr, size_t newSize);
int write_data(void* ptr, int dataSize, int nmemb, FILE* outputStream);
int write_data2(void* ptr, size_t dataSize, size_t nmemb, void* data);

class EODMarketData {
private:
    std::vector<std::string> symbol_list;
    std::string symbol_file;
    std::string api_token_file;
    std::string result_file;
    std::string url_common;
    std::string start_date;
    std::string end_date;
    std::string api_token;
    CURL* handle;

    void load_symbols();
    std::string read_api_token(const std::string& filename) const;
    std::string build_request_url(const std::string& symbol) const;
    void set_common_curl_options(const std::string& requestUrl);
    void fetch_data_to_file(const std::string& symbol);
    void fetch_data_to_memory(const std::string& symbol);
    void parse_data(const std::string& symbol, const char* rawData);

public:
    EODMarketData(const std::string& symbolFile_,
                  const std::string& apiTokenFile_,
                  const std::string& resultFile_,
                  const std::string& startDate_,
                  const std::string& endDate_);

    ~EODMarketData();

    void run_for_learning();
    void run_for_efficency();
};

#endif
