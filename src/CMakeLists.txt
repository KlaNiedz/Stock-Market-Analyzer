set(SOURCES
    main.cpp
    ui/MainWindow.h
    ui/MainWindow.cpp
    db/DatabaseManager.h
    db/DatabaseManager.cpp
    )

add_executable(StockMarketAnalyzer ${SOURCES})

target_link_libraries(StockMarketAnalyzer PRIVATE
    Qt6::Core
    Qt6::Widgets
    Qt6::Charts
    Qt6::Sql
)