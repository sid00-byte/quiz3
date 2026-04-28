#include <exception>
#include <iostream>

#include "EODMarketData.h"

using namespace std;

int main()
{
    bool bLearning = false; // Set to false for efficiency test
    try {
        EODMarketData eodMarketData(
            cIWV3000SymbolFile,
            "api_token.txt",
            "Results.txt",
            "2025-01-01",
            "2026-05-31");

        if (bLearning) 
            eodMarketData.run_for_learning();
        else 
            eodMarketData.run_for_efficency();
    }
    catch (const exception& ex) {
        cerr << "Exception: " << ex.what() << endl;
        return -1;
    }
    catch (...) {
        cerr << "Unknown exception occurred." << endl;
        return -1;
    }

    return 0;
}
/*
Symbol=MSFT
sMinOpenDate=2026-03-27, dMinOpenPrice=361.900
sMaxCloseDate=2026-03-05, dMaxClosePrice=410.680
*/