#include "MainWindow.h"

#include <QDateTime>
#include "db/Models.h"
#include "../DataService.h"
#include "HToolBar.h"
#include "ChartPanel.h"
#include "SidePanel.h"
#include "NewsPanel.h"

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    m_toolbar = new HToolBar(this);
    addToolBar(m_toolbar);

    setWindowTitle("Stock Market Analyzer");
    resize(800, 600);
    m_chartPanel = new ChartPanel(this);
    auto* splitter = new QSplitter(Qt::Horizontal, this);
    m_sidePanel = new SidePanel(this);
    m_newsPanel = new NewsPanel(this);
    auto* rightSplitter = new QSplitter(Qt::Vertical, this);
    rightSplitter->addWidget(m_sidePanel);
    rightSplitter->addWidget(m_newsPanel);
    rightSplitter->setStretchFactor(0, 1);
    rightSplitter->setStretchFactor(1, 2);

    splitter->addWidget(m_chartPanel);
    splitter->addWidget(rightSplitter);
    splitter->setStretchFactor(0, 4);
    splitter->setStretchFactor(1, 1);
    setCentralWidget(splitter);

    connect(m_toolbar, &HToolBar::instrumentChanged, this, [this](const QString& symbol) {
    qDebug() << "instrumentChanged:" << symbol << "interval:" << m_currentInterval;
    m_currentSymbol = symbol;
    m_newsPanel->clearNews();
    if (data_service) {
        data_service->setActiveTrackedSymbol(
            symbol,
            QDateTime::currentDateTime().addMonths(-1),
            QDateTime::currentDateTime(),
            m_currentInterval.isEmpty() ? "1d" : m_currentInterval
        );
        data_service->fetchAndSaveCompanyNews(symbol);
    }
    });
    connect(m_toolbar, &HToolBar::intervalChanged, this, [this](const QString& value){
    m_currentInterval = value;
    if (value == "1W") m_currentInterval = "1wk";
    if (data_service && !m_currentSymbol.isEmpty()) {
        QDateTime end = QDateTime::currentDateTime();
        QDateTime start = calculateStart(m_currentRange);
        data_service->setActiveTrackedSymbol(m_currentSymbol, start, end, m_currentInterval);
    }
    });
    connect(m_toolbar, &HToolBar::rangeChanged, this, [this](const QString& value){
    m_currentRange = value;
    if (data_service) {
        QDateTime end = QDateTime::currentDateTime();
        QDateTime start = calculateStart(m_currentRange);
        data_service->setActiveTrackedSymbol(m_currentSymbol, start, end, m_currentInterval);
    }
    });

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

}

QDateTime MainWindow::calculateStart(const QString& range) {
    QDateTime end = QDateTime::currentDateTime();
    if (range == "1D") return end.addDays(-1);
    if (range == "5D") return end.addDays(-5);
    if (range == "5M") return end.addMonths(-5);
    if (range == "1R") return end.addYears(-1);
    return end.addMonths(-1); // domyślnie 1M
}

void MainWindow::setService(DataService* service) {
    data_service = service;
    connect(data_service, &DataService::quoteReady, this, &MainWindow::onQuoteReady);
    connect(data_service, &DataService::historicalDataReady,
        m_chartPanel, &ChartPanel::onHistoricalDataReady);
    connect(data_service, &DataService::companyNewsReady,
        m_newsPanel, &NewsPanel::onNewsReady);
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

    m_currentSymbol = "BTC";
    data_service->setActiveTrackedSymbol(
        m_currentSymbol,
        QDateTime::currentDateTime().addMonths(-1),
        QDateTime::currentDateTime(),
        "1d"
    );
}

void MainWindow::onQuoteReady(const Quote& quote) {
    m_label.setText(quote.symbol + " " + QString::number(quote.currentPrice, 'f', 2));
}

void MainWindow::onCompanyNewsReady(const CompanyNews& comapnyNews) {
    m_label.setText(comapnyNews.category + "\n " + comapnyNews.headline);
}