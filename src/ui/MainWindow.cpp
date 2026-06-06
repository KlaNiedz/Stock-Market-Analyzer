#include "MainWindow.h"

#include <QDateTime>
#include "db/Models.h"
#include "../DataService.h"
#include "HToolBar.h"
#include "ChartPanel.h"
#include "SidePanel.h"

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    m_toolbar = new HToolBar(this);
    addToolBar(m_toolbar);

    connect(m_toolbar, &HToolBar::instrumentChanged, this, [this](const QString& symbol) {
    m_currentSymbol = symbol;
    if (data_service) {
        data_service->setActiveTrackedSymbol(
            symbol,
            QDateTime::currentDateTime().addMonths(-1),
            QDateTime::currentDateTime(),
            "1d"
        );
    }
    });
    connect(m_toolbar, &HToolBar::intervalChanged, this, [this](const QString& value){
    m_currentInterval = value;
    if (value == "1W") m_currentInterval = "1wk";
    if (data_service && !m_currentSymbol.isEmpty()) {
        data_service->setActiveTrackedSymbol(
            m_currentSymbol,
            QDateTime::currentDateTime().addMonths(-1),
            QDateTime::currentDateTime(),
            m_currentInterval
        );
    }
    });
    connect(m_toolbar, &HToolBar::rangeChanged, this, [this](const QString& value){
    m_currentRange = value;
    if (data_service) {
        QDateTime end = QDateTime::currentDateTime();
        QDateTime start;
        if (value == "1D") start = end.addDays(-1);
        else if (value == "5D") start = end.addDays(-5);
        else if (value == "1M") start = end.addMonths(-1);
        else if (value == "5M") start = end.addMonths(-5);
        else if (value == "1R") start = end.addYears(-1);
        data_service->setActiveTrackedSymbol(m_currentSymbol, start, end, "1d");
    }
    });

    setWindowTitle("Stock Market Analyzer");
    resize(800, 600);
    m_chartPanel = new ChartPanel(this);
    auto* splitter = new QSplitter(Qt::Horizontal, this);
    m_sidePanel = new SidePanel(this);
    connect(m_sidePanel, &SidePanel::overlayToggled,
        this, [this](const QString& type, bool enabled) {
    if (type == "MACD") {
        m_chartPanel->onMacdToggled(enabled);
        return;
    }
    if (type == "SMA20") {
        enabled ? m_chartPanel->addOverlay(ChartPanel::OverlayType::SMA20)
                : m_chartPanel->removeOverlay(ChartPanel::OverlayType::SMA20);
    } else if (type == "SMA50") {
        enabled ? m_chartPanel->addOverlay(ChartPanel::OverlayType::SMA50)
                : m_chartPanel->removeOverlay(ChartPanel::OverlayType::SMA50);
    } else if (type == "EMA20") {
        enabled ? m_chartPanel->addOverlay(ChartPanel::OverlayType::EMA20)
                : m_chartPanel->removeOverlay(ChartPanel::OverlayType::EMA20);
    }
    });
    splitter->addWidget(m_chartPanel);
    splitter->addWidget(m_sidePanel);
    splitter->setStretchFactor(0, 4);
    splitter->setStretchFactor(1, 1);
    setCentralWidget(splitter);

}

void MainWindow::setService(DataService* service) {
    data_service = service;
    connect(data_service, &DataService::quoteReady, this, &MainWindow::onQuoteReady);
    connect(data_service, &DataService::historicalDataReady,
        m_chartPanel, &ChartPanel::onHistoricalDataReady);
    data_service->setActiveTrackedSymbol(
    "BTC",
    QDateTime::currentDateTime().addMonths(-1),
    QDateTime::currentDateTime(),
    "1d"
);
    connect(m_sidePanel, &SidePanel::overlayToggled,
            this, [this](const QString& type, bool enabled) {
        if (type == "SMA20") {
            enabled ? m_chartPanel->addOverlay(ChartPanel::OverlayType::SMA20)
                    : m_chartPanel->removeOverlay(ChartPanel::OverlayType::SMA20);
        } else if (type == "SMA50") {
            enabled ? m_chartPanel->addOverlay(ChartPanel::OverlayType::SMA50)
                    : m_chartPanel->removeOverlay(ChartPanel::OverlayType::SMA50);
        } else if (type == "EMA20") {
            enabled ? m_chartPanel->addOverlay(ChartPanel::OverlayType::EMA20)
                    : m_chartPanel->removeOverlay(ChartPanel::OverlayType::EMA20);
        }
    });
}

void MainWindow::onQuoteReady(const Quote& quote) {
    m_label.setText(quote.symbol + " " + QString::number(quote.currentPrice, 'f', 2));
}

void MainWindow::onCompanyNewsReady(const CompanyNews& comapnyNews) {
    m_label.setText(comapnyNews.category + "\n " + comapnyNews.headline);
}