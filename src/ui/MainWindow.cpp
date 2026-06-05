#include "MainWindow.h"

#include "../DataService.h"
#include "HToolBar.h"
#include "ChartPanel.h"

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    m_toolbar = new HToolBar(this);
    addToolBar(m_toolbar);

    connect(m_toolbar, &HToolBar::instrumentChanged, this, [this](const QString& value){
        m_currentSymbol = value;
    });
    connect(m_toolbar, &HToolBar::intervalChanged, this, [this](const QString& value){
        m_currentInterval = value;
    });
    connect(m_toolbar, &HToolBar::rangeChanged, this, [this](const QString& value){
        m_currentRange = value;
    });

    setWindowTitle("Stock Market Analyzer");
    resize(800, 600);
    m_chartPanel = new ChartPanel(this);
    setCentralWidget(m_chartPanel);

}

void MainWindow::setService(DataService* service) {
    data_service = service;
    connect(data_service, &DataService::quoteReady, this, &MainWindow::onQuoteReady);
    connect(m_toolbar, &HToolBar::instrumentChanged, data_service, &DataService::fetchAndSaveQuote);


}

void MainWindow::onQuoteReady(const Quote& quote) {
    m_label.setText(quote.symbol + " " + QString::number(quote.currentPrice, 'f', 2));
}

void MainWindow::onCompanyNewsReady(const CompanyNews& comapnyNews) {
    m_label.setText(comapnyNews.category + "\n " + comapnyNews.headline);
}