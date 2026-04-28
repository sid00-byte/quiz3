(1) Get the repo
	Clone the starter codes: https://classroom.github.com/a/YourClassEODMarketDataRepo

(2) Edit EODMarketData.cpp
(2.1) Fetch & filter
	Source: EOD Historical Data (EODHD)
	Symbol: MSFT
	Date window to analyze: 2026-03-01 to 2026-03-31
	Do not hard-code MSFT inside the literal request URL. Build the URL from variables/parameters.
	Do not change any provided global fetch dates; filter after retrieval to keep only the target window above.

(2.2) Compute (use unadjusted prices):
	Date with minimum Open
	Date with maximum Close (not adjusted close price)
	Print exactly (3 lines, 3 decimals):
		Symbol=MSFT
		sMinOpenDate=yyyy-mm-dd, dMinOpenPrice=000.000
		sMaxCloseDate=yyyy-mm-dd, dMaxClosePrice=999.999
		Paste these three lines as comments directly below main().

(3) Submit
(3.1) Push Commit and push EODMarketData.cpp to your GitHub Classroom repo.
(3.2) Download the updated EODMarketData.cpp from GitHub and submit it to NYU Brightspace – Quiz 3.
