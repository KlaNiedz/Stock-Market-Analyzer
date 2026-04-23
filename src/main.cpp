#include <QApplication>
#include "ui/MainWindow.h"
#include "db/DatabaseManager.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    DatabaseManager dbManager;
    if (!dbManager.openConnection("prices.db")){
        return -1;
    }

    MainWindow window;
    window.show();

    return app.exec();
}