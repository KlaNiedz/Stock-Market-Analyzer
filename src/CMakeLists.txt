set(SOURCES
    main.cpp
    ui/MainWindow.h
    ui/MainWindow.cpp
    ui/HToolBar.h
    ui/HToolBar.cpp
    ui/ChartPanel.h
    ui/ChartPanel.cpp
    ui/SidePanel.h
    ui/SidePanel.cpp
    ui/NewsPanel.h
    ui/NewsPanel.cpp
    db/Models.h
    db/DatabaseManagerInterface.h
    db/DatabaseManager.h
    db/DatabaseManager.cpp
    db/DatabaseManagerMock.h
    api/FinnhubClientInterface.h
    api/FinnhubClient.h
    api/FinnhubClient.cpp
    api/FinnhubClientMock.h
    api/YahooFinanceClientInterface.h
    api/YahooFinanceClient.h
    api/YahooFinanceClient.cpp
    api/YahooFinanceClientMock.h
    api/FinnhubWebSocketClientInterface.h
    api/FinnhubWebSocketClient.h
    api/FinnhubWebSocketClient.cpp
    api/FinnhubWebSocketClientMock.h
    DataService.h
    DataService.cpp
    IndicatorsCalculator.h
    IndicatorsCalculator.cpp
    )

add_executable(StockMarketAnalyzer ${SOURCES})

find_package(Boost REQUIRED)

target_link_libraries(StockMarketAnalyzer PRIVATE
    Qt6::Core
    Qt6::Widgets
    Qt6::Charts
    Qt6::Sql
    Qt6::Network
    Qt6::WebSockets
    Boost::boost
)

target_include_directories(StockMarketAnalyzer PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/..
)