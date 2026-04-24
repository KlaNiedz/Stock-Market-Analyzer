set(SOURCES
    DatabaseTests.cpp
    ../src/db/DatabaseManager.cpp
)

include(FetchContent)

FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG        v3.5.2
)
FetchContent_MakeAvailable(Catch2)
add_executable(UnitTests ${SOURCES})
target_link_libraries(UnitTests
    PRIVATE
        Catch2::Catch2WithMain
        Qt6::Sql
)
target_include_directories(UnitTests PRIVATE ../src/db)

include(Catch)
catch_discover_tests(UnitTests)