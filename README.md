# Stock Market Analyzer


## Authors
- Klaudia Niedziałkowska 
- Jakub Barszczewski

## Final Documentation
[Documentation](docs/FinalDocumentation.pdf)

## Features
- **Asynchronous Architecture:** Utilizes `QNetworkAccessManager` for non-blocking UI during API calls.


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

- `api/` - FinnHub API client (`FinnhubClient`) with `FinnhubClientInterface` for dependency injection. Handles async HTTP requests via `QNetworkAccessManager`.

- `db/` - SQLite database layer (`DatabaseManager`) with `DatabaseManagerInterface`. Contains data models (`Models.h`) and SQL queries (`DatabaseQueries.h`).

- `ui/` - Qt `MainWindow` - displays real-time stock quotes fetched from the API.

- `DataService` - connects the API client with the database. Fetches quotes, persists them to SQLite, and notifies the UI via Qt signals.

- `tests/` - unit tests (Catch2) using mock classes(`FinnhubClientMock`, `DatabaseManagerMock`) to test `DataService` without network or database.