#!/bin/bash

echo "Budowanie projektu: Stock Market Analyzer (Linux)"


if ! pkg-config --exists Qt6Core 2>/dev/null && [ -z "$CMAKE_PREFIX_PATH" ]; then
    echo "[!] Nie wykryto Qt6 przez pkg-config."
    echo "[!] Jesli Qt jest zainstalowane niestandardowo, ustaw:"
    echo "    export CMAKE_PREFIX_PATH=/sciezka/do/Qt/6.x.x/gcc_64"
    echo "[!] Dla Ubuntu/Debian mozna zainstalowac: sudo apt install qt6-base-dev"
    exit 1
fi

mkdir -p build
cd build

echo "[+] Konfiguracja CMake..."
cmake ..
if [ $? -ne 0 ]; then
    echo "[!] Blad konfiguracji."
    exit 1
fi

echo "[+] Kompilacja..."
make -j$(nproc)
if [ $? -ne 0 ]; then
    echo "[!] Blad kompilacji."
    exit 1
fi

echo "[+] Uruchamianie testow jednostkowych..."
if [ -f "./tests/UnitTests" ]; then
    chmod +x ./tests/UnitTests
    ./tests/UnitTests
else
    echo "[!] Nie znaleziono pliku UnitTests w build/tests/"
fi

echo "Gotowe!"
