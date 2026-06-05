_default:
    just --list

build:
    cmake -B build -S .
    cmake --build build

run:
    ./build/src/StockMarketAnalyzer

test:
    cd build && ctest --output-on-failure

lint:
    cmake --build build --target all # Clang-tidy działa podczas kompilacji

format:
    cmake --build build --target format

docs:
    cmake --build build --target docs