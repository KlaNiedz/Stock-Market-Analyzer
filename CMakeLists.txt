cmake_minimum_required(VERSION 3.16)

project(StockMarketAnalyzer VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets Charts Sql Network Test)

qt_standard_project_setup()

add_subdirectory(lib)
add_subdirectory(src)
add_subdirectory(tests)

target_include_directories(StockMarketAnalyzer PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/src 
)