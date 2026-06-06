#include "ChartPanel.h"
#include "../db/Models.h"
#include <QChartView>
#include <QSplitter>
#include <QWidget>
#include <QLineSeries>
#include <QVBoxLayout>
#include <QCandlestickSeries>
#include <QCandlestickSet>
#include <QDateTimeAxis>
#include <QValueAxis>


ChartPanel::ChartPanel(QWidget* parent) : QWidget(parent),
    m_chartView(new QChartView),
    m_splitter(new QSplitter(Qt::Vertical, this)) {
        QVBoxLayout *layout = new QVBoxLayout(this);
        layout->addWidget(m_chartView);
        layout->addWidget(m_splitter);
    }
void ChartPanel::addSubplot(const QString& symbol){
    QChartView *subplot = new QChartView(m_splitter);
    m_splitter->addWidget(subplot);
    m_subplots.insert(symbol, subplot);
}
void ChartPanel::removeSubplot(const QString& symbol) {
    if (m_subplots.contains(symbol)) {
        m_subplots[symbol]->hide();
        m_subplots[symbol]->deleteLater();
        m_subplots.remove(symbol);
    }
}
void ChartPanel::addOverlay(const OverlayType& symbol) {
    QLineSeries *overlay = new QLineSeries(this);
    m_chartView->chart()->addSeries(overlay);
    m_overlays.insert(symbol, overlay);
}
void ChartPanel::removeOverlay(const OverlayType& symbol) {
    if (m_overlays.contains(symbol)) {
        m_chartView->chart()->removeSeries(m_overlays[symbol]);
        m_overlays[symbol]->deleteLater();
        m_overlays.remove(symbol);
    }
}
void ChartPanel::onHistoricalDataReady(const HistoricalData& data) {
    QCandlestickSeries* series = new QCandlestickSeries();
    series->setIncreasingColor(Qt::green);
    series->setDecreasingColor(Qt::red);

    for (const auto& candle : data.candles) {
        series->append(new QCandlestickSet(
            candle.open, candle.high, candle.low, candle.close, candle.timestamp
        ));
    }

    QChart* chart = new QChart();
    chart->addSeries(series);

    QDateTimeAxis* axisX = new QDateTimeAxis();
    axisX->setFormat("MMM dd");
    chart->addAxis(axisX, Qt::AlignBottom);
    series->attachAxis(axisX);

    QValueAxis* axisY = new QValueAxis();
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisY);

    chart->setTitle(data.symbol);
    chart->legend()->hide();

    m_chartView->setChart(chart);
    qDebug() << "candles count:" << data.candles.size();
}
