#include <QApplication>

#include "DataService.h"
#include "api/FinnhubClient.h"
#include "api/FinnhubWebSocketClient.h"
#include "api/YahooFinanceClient.h"
#include "db/DatabaseManager.h"
#include "ui/MainWindow.h"

const QString API_KEY = "d7muo9hr01qngrvpgln0d7muo9hr01qngrvpglng";

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setStyleSheet(R"(
    QMainWindow, QWidget {
        background-color: #1a1a2e;
        color: #e0e0e0;
    }
    QToolBar {
        background-color: #16213e;
        border-bottom: 1px solid #333;
        spacing: 4px;
        padding: 4px;
    }
    QPushButton {
        background-color: transparent;
        border: 1px solid #444;
        border-radius: 3px;
        padding: 2px 8px;
        color: #aaa;
    }
    QPushButton:checked {
        background-color: #0f3460;
        color: #90caf9;
        border-color: #90caf9;
    }
    QPushButton:hover {
        border-color: #90caf9;
        color: #90caf9;
    }
    QComboBox {
        background-color: #0f3460;
        border: 1px solid #444;
        border-radius: 4px;
        padding: 2px 8px;
        color: #90caf9;
    }
    QComboBox QAbstractItemView {
        background-color: #16213e;
        color: #90caf9;
        selection-background-color: #0f3460;
    }
    QGroupBox {
        border: 1px solid #333;
        border-radius: 4px;
        margin-top: 8px;
        color: #666;
        font-size: 11px;
    }
    QGroupBox::title {
        subcontrol-origin: margin;
        left: 8px;
        padding: 0 4px;
    }
    QChartView {
    background-color: #0d1117;
    }
    QCheckBox {
        color: #aaa;
        spacing: 6px;
    }
    QCheckBox::indicator:checked {
        background-color: #0f3460;
        border: 1px solid #90caf9;
        border-radius: 2px;
    }
    QCheckBox::indicator:unchecked {
        border: 1px solid #444;
        border-radius: 2px;
        background-color: transparent;
    }
    QListWidget {
        background-color: #0d1117;
        border: 1px solid #333;
        color: #ccc;
    }
    QListWidget::item {
        padding: 6px;
        border-bottom: 1px solid #1e1e2e;
    }
    QListWidget::item:hover {
        background-color: #16213e;
    }
    QSplitter::handle {
        background-color: #333;
    }
    QScrollBar:vertical {
        background: #0d1117;
        width: 6px;
    }
    QScrollBar::handle:vertical {
        background: #444;
        border-radius: 3px;
    }
)");
    DatabaseManager dbManager;
    if (dbManager.openConnection("prices.db")) {
        if (!dbManager.initTables()) {
            return -1;
        }
        dbManager.addInstrument("Bitcoin", "BTC");
        dbManager.addInstrument("Ethereum", "ETH");
    }

    MainWindow window;

    FinnhubClient* finnhubClient = new FinnhubClient(API_KEY, &window);
    FinnhubWebSocketClient* finnhubWebSocketClient = new FinnhubWebSocketClient(API_KEY, &window);
    YahooFinanceClient* yahooFinanceClient = new YahooFinanceClient(&window);
    DataService* dataService = new DataService(&dbManager, finnhubClient, yahooFinanceClient,
                                               finnhubWebSocketClient, &window);
    window.setService(dataService);

    window.show();

    //dataService->fetchAndSaveQuote("XRP");
    //dataService->fetchAndSaveCompanyNews("BTC");

    return app.exec();
}