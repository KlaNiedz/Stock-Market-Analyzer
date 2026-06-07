# Stock Market Analyzer


## Authors
- Klaudia Niedziałkowska 
- Jakub Barszczewski

## Final Documentation
[Documentation](docs/FinalDocumentation.pdf)

## Features
- **Asynchronous Architecture:** Utilizes `QNetworkAccessManager` for non-blocking UI during API calls.
- **Real-time Live Streaming:** Integration with Finnhub WebSocket API for receiving live stock ticks and volume data without blocking the UI thread.
- **Historical Data Analysis:** Fetching and plotting historical OHLCV (Open, High, Low, Close, Volume) candlestick data over customizable date ranges and intervals via Yahoo Finance API.
- **Custom Charting Engine:** Interactive candlestick charts built with QChartView, featuring mouse-drag navigation.
- **News Feed:** Dedicated side-panel displaying relevant, company-specific financial news fetched asynchronously, with built-in source filtering.
- **Data Export:** Built-in functionality to export the current chart view to an image file (PNG) or raw numerical data to a spreadsheet format (CSV).


## Technologies
- **Language:** C++23
- **Framework:** Qt 6.x (Modules: `Core`, `Widgets`, `Network`, `Sql`)
- **Build System:** CMake
- **Database:** SQLite 3

## Requirements
- **Qt 6 SDK** (including Network and Sql modules)
- **CMake** (3.16 or higher)
- **C++ Compiler** (GCC, Clang, or MSVC)
- **Additional tools** `clang-format`, `clang-tidy`, `doxygen`.

## Installation and Building
1. Clone the repository
    ``` bash
    git clone https://gitlab-stud.elka.pw.edu.pl/jbarszcz/stock-market-analyzer.git
    cd stock-market-analyzer
    ```
2. Build the projekt
    ```bash
    just build
    ```
3. Run the application
    ```bash
    just run
    ```
### Other useful commands
- `just test` - Runs unit tests (Catch2)
- `just lint` - Runs static analysis (Clang-Tidy)
- `just format` - Auto-formats code (Clang-Format)
- `just docs` - Generates API documentation (Doxygen)
## Project Structure

- `api/`
    - FinnHub API client (`FinnhubClient`) with `FinnhubClientInterface` for dependency injection. Handles async HTTP requests via `QNetworkAccessManager`. 
    - FinnHub API WebSocket Interface client (`FinnhubWebSocketClient`) with `FinnhubWebSocketClientInterface` for dependency injection. Handles async HTTP requests via `QWebSocket`. 
    - Yahoo Finance API client (`YahooFinanceClient`) with `YahooFinanceClientInterface` for dependency injection. Handles async HTTP requests via `QNetworkAccessManager`. 

- `db/` - SQLite database layer (`DatabaseManager`) with `DatabaseManagerInterface`. Contains data models (`Models.h`) and SQL queries (`DatabaseQueries.h`).

- `ui/` 
    - Qt `MainWindow` - displays real-time stock quotes fetched from the API.
    - `HToolBar` - Top navigation for selecting tickers/intervals, featuring a live price ticker.
    - `ChartPanel` - Advanced interactive charting for OHLCV candles and technical overlays (SMA/EMA/MACD).
    - `SidePanel` - Controls for toggling specific analytical overlays on the chart.
    - `NewsPanel` - Displays and filters asynchronous company-related financial news.

- `DataService` - connects the API client with the database. 
Coordinates data fetching and manages live WebSocket stream transitions when switching tickers. Persists data to SQLite, and notifies the UI via Qt signals.

- `IndicatorsCalculator` - math module for technical analysis.

- `tests/` - unit tests (Catch2) using mock classes(`FinnhubClientMock`, `FinnhubWebSocketClientMock`, `DatabaseManagerMock`, `YahooFinanceClientMock`) to test `DataService` without network or database.