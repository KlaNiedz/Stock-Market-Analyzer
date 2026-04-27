#include <QApplication>
#include "ui/MainWindow.h"
#include "db/DatabaseManager.h"
#include "api/FinnhubClient.h"
#include "DataService.h"

const QString API_KEY = "d7muo9hr01qngrvpgln0d7muo9hr01qngrvpglng";

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    DatabaseManager dbManager;
    if (dbManager.openConnection("prices.db")){
        if(!dbManager.initTables()) {
            return -1;
            }
        dbManager.addInstrument("Bitcoin", "BTC");
        dbManager.addInstrument("Ethereum", "ETH");
    }

    MainWindow window;

    FinnhubClient* finnhubClient = new FinnhubClient(API_KEY, &window);
    DataService* dataService = new DataService(&dbManager, finnhubClient, &window);
    window.setService(dataService);
    
    window.show();

    dataService->fetchAndSaveQuote("BTC");

    return app.exec();
}