#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QLabel>
#include <QMainWindow>
#include <QToolBar>

#include "../DataService.h"
#include "HToolBar.h"
#include "ChartPanel.h"
#include "SidePanel.h"
#include "NewsPanel.h"


class MainWindow : public QMainWindow {
    Q_OBJECT
    QLabel m_label;

   public:
    explicit MainWindow(QWidget* parent = nullptr);
    void setService(DataService* service);

   private:
    void onQuoteReady(const Quote& quote);
    void onCompanyNewsReady(const CompanyNews& comapnyNews);
    QDateTime calculateStart(const QString& range);

    QString m_currentSymbol;
    QString m_currentInterval;
    QString m_currentRange;

    HToolBar* m_toolbar = nullptr;
    ChartPanel* m_chartPanel = nullptr;
    SidePanel* m_sidePanel = nullptr;
    NewsPanel* m_newsPanel = nullptr;


    // TO DO
    void onHistoricalDataReady();
    void onCurrentPriceReady();

    DataService* data_service;
};

#endif