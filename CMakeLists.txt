cmake_minimum_required(VERSION 3.16)

project(StockMarketAnalyzer VERSION 1.0 LANGUAGES CXX)

include(CTest)
enable_testing()

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets Charts Sql Network WebSockets Test)

qt_standard_project_setup()

if(NOT MSVC)
    add_compile_options(-Wall -Wextra -Werror -Wpedantic)
else()
    add_compile_options(/W4 /WX)
endif()

if(NOT MSVC)
        add_compile_options(--coverage -O0 -g)
        add_link_options(--coverage)
endif()

add_subdirectory(lib)
add_subdirectory(src)
add_subdirectory(tests)

target_include_directories(StockMarketAnalyzer PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/src 
)

# Linter (Clang-Tidy)
find_program(CLANG_TIDY_EXE NAMES "clang-tidy")
if(CLANG_TIDY_EXE)
    set(CMAKE_CXX_CLANG_TIDY ${CLANG_TIDY_EXE};-config=;--warnings-as-errors=*)
    message(STATUS "Clang-tidy found and enabled")
endif()

# Formater (Clang-Format)
find_program(CLANG_FORMAT_EXE NAMES "clang-format")
if(CLANG_FORMAT_EXE)
    file(GLOB_RECURSE ALL_CXX_FILES 
        src/*.cpp src/*.h 
        tests/*.cpp tests/*.h 
        lib/*.cpp lib/*.h)
    add_custom_target(format
        COMMAND ${CLANG_FORMAT_EXE} -i -style=file ${ALL_CXX_FILES}
        COMMENT "Formatting code with clang-format..."
    )
endif()

# Dokumentacja (Doxygen)
find_package(Doxygen)
if(DOXYGEN_FOUND)
    set(DOXYGEN_GENERATE_HTML YES)
    set(DOXYGEN_BUILTIN_STL_SUPPORT YES)
    set(DOXYGEN_GENERATE_LATEX YES) 
    set(DOXYGEN_USE_PDFLATEX YES) 
    set(DOXYGEN_PDF_HYPERLINKS YES)
    doxygen_add_docs(docs 
        ${CMAKE_CURRENT_SOURCE_DIR}/src 
        ${CMAKE_CURRENT_SOURCE_DIR}/lib
        COMMENT "Generating API documentation..."
    )
endif()