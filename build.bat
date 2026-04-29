@echo off
setlocal enabledelayedexpansion

echo Budowanie projektu: Stock Market Analyzer (Windows)

:: --- BUDOWANIE ---
if not exist build mkdir build
cd build
if exist CMakeCache.txt del CMakeCache.txt

echo [+] Konfiguracja CMake...
cmake ..
if %errorlevel% neq 0 (
    echo [!] BLAD KONFIGURACJI. Upewnij sie, ze CMake i kompilator sa w PATH.
    pause
    exit /b %errorlevel%
)

echo [+] Kompilacja...
cmake --build . --parallel 4
if %errorlevel% neq 0 (
    echo [!] BLAD KOMPILACJI.
    pause
    exit /b %errorlevel%
)

:: --- TESTY ---
if exist "UnitTests.exe" (
    set "TEST_PATH=UnitTests.exe"
) else if exist "Debug\UnitTests.exe" (
    set "TEST_PATH=Debug\UnitTests.exe"
) else if exist "Release\UnitTests.exe" (
    set "TEST_PATH=Release\UnitTests.exe"
)

if defined TEST_PATH (
    echo [+] Znaleziono testy w: %TEST_PATH%
    "%TEST_PATH%" -v high
    if %errorlevel% neq 0 (
        echo [!] Testy nie przeszly.
        pause
        exit /b %errorlevel%
    )
) else (
    echo [!] Nie znaleziono UnitTests.exe. Pominieto testy.
)

echo Gotowe!
pause