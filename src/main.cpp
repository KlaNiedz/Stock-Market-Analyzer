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