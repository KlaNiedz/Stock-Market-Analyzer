#include <QApplication>
#include "ui/MainWindow.h"
#include "db/DatabaseManager.h"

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
    window.show();

    return app.exec();
}