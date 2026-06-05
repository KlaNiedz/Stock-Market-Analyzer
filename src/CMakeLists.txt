set(SOURCES
    main.cpp
    ui/MainWindow.h
    ui/MainWindow.cpp
    ui/HToolBar.h
    ui/HToolBar.cpp
    ui/ChartPanel.h
    ui/ChartPanel.cpp
    db/Models.h
    db/DatabaseManagerInterface.h
    db/DatabaseManager.h
    db/DatabaseManager.cpp
    db/DatabaseManagerMock.h
    api/FinnhubClientInterface.h
    api/FinnhubClient.h
    api/FinnhubClient.cpp
    api/FinnhubClientMock.h
    DataService.h
    DataService.cpp
    )

add_executable(StockMarketAnalyzer ${SOURCES})

target_link_libraries(StockMarketAnalyzer PRIVATE
    Qt6::Core
    Qt6::Widgets
    Qt6::Charts
    Qt6::Sql
    Qt6::Network
)

target_include_directories(StockMarketAnalyzer PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/..
)