#include "MainWindow.h"

#include "../DataService.h"

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent), m_label("Hello World") {
    setWindowTitle("Stock Market Analyzer");
    resize(800, 600);
    m_label.setAlignment(Qt::AlignCenter);
    setCentralWidget(&m_label);
}

void MainWindow::setService(DataService* service) {
    data_service = service;
    connect(data_service, &DataService::quoteReady, this, &MainWindow::onQuoteReady);
}

void MainWindow::onQuoteReady(const Quote& quote) {
    m_label.setText(quote.symbol + " " + QString::number(quote.currentPrice, 'f', 2));
}

void MainWindow::onCompanyNewsReady(const CompanyNews& comapnyNews) {
    m_label.setText(comapnyNews.category + "\n " + comapnyNews.headline);
}