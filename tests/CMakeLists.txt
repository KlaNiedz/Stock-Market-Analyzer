set(SOURCES
    DatabaseTests.cpp
    ../src/db/DatabaseManager.cpp
    ModelsTests.cpp
    ../src/DataService.h
    ../src/DataService.cpp
    ../src/api/FinnhubClientInterface.h
    ../src/api/FinnhubClientMock.h
    ../src/api/YahooFinanceClientInterface.h
    ../src/api/YahooFinanceClientMock.h
    ../src/api/FinnhubWebSocketClientInterface.h
    ../src/api/FinnhubWebSocketClientMock.h
)

include(FetchContent)

FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG        v3.5.2
)
FetchContent_MakeAvailable(Catch2)
add_executable(UnitTests ${SOURCES}
  ModelsTests.cpp
  DataServiceTests.cpp)
target_link_libraries(UnitTests
    PRIVATE
        Catch2::Catch2WithMain
        Qt6::Sql
        Qt6::Core
        Qt6::Network
        Qt6::Test
        Qt6::WebSockets
)
target_include_directories(UnitTests PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../src
    ${CMAKE_CURRENT_SOURCE_DIR}/../src/api
    ${CMAKE_CURRENT_SOURCE_DIR}/../src/db
)
include(Catch)
if(WIN32)
    add_test(NAME UnitTests COMMAND UnitTests)
else()
    catch_discover_tests(UnitTests)
endif()