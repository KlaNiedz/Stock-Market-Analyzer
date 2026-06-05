#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QLabel>
#include <QMainWindow>
#include <QToolBar>

#include "../DataService.h"
#include "HToolBar.h"
#include "ChartPanel.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
    QLabel m_label;

   public:
    explicit MainWindow(QWidget* parent = nullptr);
    void setService(DataService* service);

   private:
   QString m_currentSymbol;
    QString m_currentInterval;
    QString m_currentRange;
    void onQuoteReady(const Quote& quote);
    void onCompanyNewsReady(const CompanyNews& comapnyNews);
    HToolBar* m_toolbar = nullptr;
    ChartPanel* m_chartPanel = nullptr;

    DataService* data_service;
};

#endif