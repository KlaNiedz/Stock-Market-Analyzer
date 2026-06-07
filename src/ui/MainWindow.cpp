#include "MainWindow.h"

#include <QDateTime>
#include <QFileDialog>

#include "../DataService.h"
#include "ChartPanel.h"
#include "HToolBar.h"
#include "NewsPanel.h"
#include "SidePanel.h"
#include "db/Models.h"

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    m_toolbar = new HToolBar(this);
    addToolBar(m_toolbar);

    setWindowTitle("Stock Market Analyzer");
    resize(1400, 800);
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
                symbol, calculateStart(m_currentRange.isEmpty() ? "1M" : m_currentRange),
                QDateTime::currentDateTime(),
                m_currentInterval.isEmpty() ? "1d" : m_currentInterval);
            data_service->fetchAndSaveQuote(symbol);
            data_service->fetchAndSaveCompanyNews(symbol);
        }
    });
    connect(m_toolbar, &HToolBar::intervalChanged, this, [this](const QString& value) {
        m_currentInterval = value;
        if (value == "1W") m_currentInterval = "1wk";
        if (data_service && !m_currentSymbol.isEmpty()) {
            QDateTime end = QDateTime::currentDateTime();
            QDateTime start = calculateStart(m_currentRange);
            data_service->setActiveTrackedSymbol(m_currentSymbol, start, end, m_currentInterval);
        }
    });
    connect(m_toolbar, &HToolBar::rangeChanged, this, [this](const QString& value) {
        m_currentRange = value;
        if (data_service && !m_currentSymbol.isEmpty()) {
            QDateTime end = QDateTime::currentDateTime();
            QDateTime start = calculateStart(m_currentRange);
            data_service->setActiveTrackedSymbol(
                m_currentSymbol, start, end,
                m_currentInterval.isEmpty() ? "1d" : m_currentInterval);
        }
    });
    connect(m_sidePanel, &SidePanel::exportPngRequested, this, [this]() {
        QString path = QFileDialog::getSaveFileName(this, "Zapisz PNG", "", "PNG (*.png)");
        if (!path.isEmpty()) m_chartPanel->exportToPng(path);
    });

    connect(m_sidePanel, &SidePanel::exportCsvRequested, this, [this]() {
        QString path = QFileDialog::getSaveFileName(this, "Zapisz CSV", "", "CSV (*.csv)");
        if (!path.isEmpty()) m_chartPanel->exportToCsv(path);
    });
}

QDateTime MainWindow::calculateStart(const QString& range) {
    QDateTime end = QDateTime::currentDateTime();
    if (range == "1D") return end.addDays(-1);
    if (range == "5D") return end.addDays(-5);
    if (range == "5M") return end.addMonths(-5);
    if (range == "1R") return end.addYears(-1);
    return end.addMonths(-1);  // domyślnie 1M
}

void MainWindow::setService(DataService* service) {
    data_service = service;
    connect(data_service, &DataService::historicalDataReady, m_chartPanel,
            &ChartPanel::onHistoricalDataReady);
    connect(data_service, &DataService::companyNewsReady, m_newsPanel, &NewsPanel::onNewsReady);
    connect(data_service, &DataService::quoteReady, m_toolbar, &HToolBar::updateQuote);
    connect(m_sidePanel, &SidePanel::overlayToggled, this,
            [this](const QString& type, bool enabled) {
                if (type == "MACD") {
                    m_chartPanel->onMacdToggled(enabled);
                } else if (type == "SMA20") {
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

    m_currentSymbol = "BTC-USD";
    data_service->setActiveTrackedSymbol(m_currentSymbol,
                                         QDateTime::currentDateTime().addMonths(-1),
                                         QDateTime::currentDateTime(), "1d");
    data_service->fetchAndSaveQuote(m_currentSymbol);
    data_service->fetchAndSaveCompanyNews(m_currentSymbol);
}
