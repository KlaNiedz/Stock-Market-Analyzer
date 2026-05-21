#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QLabel>
#include <QMainWindow>

#include "../DataService.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
    QLabel m_label;

   public:
    explicit MainWindow(QWidget* parent = nullptr);
    void setService(DataService* service);

   private:
    void onQuoteReady(const Quote& quote);
    void onCompanyNewsReady(const CompanyNews& comapnyNews);

    // TO DO
    void onHistoricalDataReady();
    void onCurrentPriceReady();

    DataService* data_service;
};
#endif