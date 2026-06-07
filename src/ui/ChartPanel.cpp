#include "ChartPanel.h"
#include "../db/Models.h"
#include "../IndicatorsCalculator.h"
#include <cmath>
#include <QChartView>
#include <QSplitter>
#include <QWidget>
#include <QLineSeries>
#include <QVBoxLayout>
#include <QCandlestickSeries>
#include <QCandlestickSet>
#include <QDateTimeAxis>
#include <QValueAxis>
#include <QFile>
#include <QTextStream>
#include <QPixmap>
#include <QDateTime>
#include <QWheelEvent>
#include <QMouseEvent>
#include <QPen>
#include <QColor>


ChartPanel::ChartPanel(QWidget* parent) : QWidget(parent),
    m_chartView(new QChartView),
    m_splitter(new QSplitter(Qt::Vertical, this)) {
        m_chartView->setRubberBand(QChartView::NoRubberBand);
        m_chartView->setDragMode(QGraphicsView::ScrollHandDrag);
        m_chartView->viewport()->installEventFilter(this);
        m_chartView->setInteractive(true);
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
void ChartPanel::addOverlay(const OverlayType& type) {
    m_activeOverlays.insert(type);
    if (m_overlays.contains(type)) {
        removeOverlay(type);
    }
    QLineSeries* series = new QLineSeries();
    QList<double> values;
    QPen pen = series->pen();
    pen.setWidth(2);

    if (type == OverlayType::SMA20) {
        values = IndicatorsCalculator::calculateSMA(m_closePrices, 20);
        pen.setColor(QColor("blue"));
    } else if (type == OverlayType::SMA50) {
        values = IndicatorsCalculator::calculateSMA(m_closePrices, 50);
        pen.setColor(QColor("orange"));
    } else if (type == OverlayType::EMA20) {
        values = IndicatorsCalculator::calculateEMA(m_closePrices, 20);
        pen.setColor(QColor("purple"));
    }
    series->setPen(pen);

    for (int i = 0; i < values.size(); ++i) {
        if (values[i] != 0.0)
            series->append(m_timestamps[i], values[i]);
    }

    m_chartView->chart()->addSeries(series);
    series->attachAxis(m_chartView->chart()->axes(Qt::Vertical).first());
    series->attachAxis(m_chartView->chart()->axes(Qt::Horizontal).first());
    m_overlays.insert(type, series);
}

void ChartPanel::removeOverlay(const OverlayType& type) {
    m_activeOverlays.remove(type);
    if (m_overlays.contains(type)) {
        m_chartView->chart()->removeSeries(m_overlays[type]);
        m_overlays[type]->deleteLater();
        m_overlays.remove(type);
    }
}
void ChartPanel::onHistoricalDataReady(const HistoricalData& data) {
    for (auto* series : m_overlays) {
    m_chartView->chart()->removeSeries(series);
    series->deleteLater();
    }
    for (auto* subplot : m_subplots) {
    subplot->hide();
    subplot->deleteLater();
    }
    m_subplots.clear();
    m_overlays.clear();
    m_timestamps.clear();
    m_closePrices.clear();
    m_lastCandles = data.candles;
    for (const auto& candle : data.candles) {
        if (!std::isnan(candle.close) && !std::isinf(candle.close) && candle.close > 0.0) {
            m_closePrices.append(candle.close);
            m_timestamps.append(candle.timestamp);
}
    }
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

    chart->setBackgroundBrush(QBrush(QColor("#0d1117")));
    chart->setPlotAreaBackgroundBrush(QBrush(QColor("#0d1117")));
    chart->setPlotAreaBackgroundVisible(true);
    QPen gridPen(QColor("#222"));
    chart->axes(Qt::Horizontal).first()->setGridLinePen(gridPen);
    chart->axes(Qt::Vertical).first()->setGridLinePen(gridPen);
    chart->axes(Qt::Horizontal).first()->setLinePen(QPen(QColor("#444")));
    chart->axes(Qt::Vertical).first()->setLinePen(QPen(QColor("#444")));
    chart->axes(Qt::Horizontal).first()->setLabelsColor(QColor("#666"));
    chart->axes(Qt::Vertical).first()->setLabelsColor(QColor("#666"));
    chart->setTitleBrush(QBrush(QColor("#90caf9")));

    m_chartView->setChart(chart);
    for (auto it = m_overlays.begin(); it != m_overlays.end(); ++it) {
        m_chartView->chart()->removeSeries(it.value());
        it.value()->deleteLater();
    }
    m_overlays.clear();
    QList<OverlayType> activeOverlays;

    for (const auto& type : m_activeOverlays) {
        addOverlay(type);
    }
    if (m_macdActive) {
        onMacdToggled(true);
    }

}

void ChartPanel::onMacdToggled(bool enabled) {
    if (enabled && m_subplots.contains("MACD")) {
        removeSubplot("MACD");
    }
    if (m_closePrices.isEmpty()) return;
    m_macdActive = enabled;
    if (!enabled) {
        removeSubplot("MACD");
        return;
    }

    MacdResult macd = IndicatorsCalculator::calculateMACD(m_closePrices);
    qDebug() << "closePrices size:" << m_closePrices.size() << "first:" << m_closePrices.first();
    QLineSeries* macdLine = new QLineSeries();
    QLineSeries* signalLine = new QLineSeries();
    macdLine->setName("MACD");
    signalLine->setName("Signal");
    signalLine->setColor(Qt::red);

    for (int i = 0; i < macd.macdLine.size(); ++i) {
        if (i < m_timestamps.size() && !qIsNaN(macd.macdLine[i])) {
            macdLine->append(m_timestamps[i], macd.macdLine[i]);
        }
        if (i < m_timestamps.size() && !qIsNaN(macd.signalLine[i]) && macd.signalLine[i] != 0.0) {
            signalLine->append(m_timestamps[i], macd.signalLine[i]);
        }
    }
    QChart* chart = new QChart();
    chart->addSeries(macdLine);
    chart->addSeries(signalLine);
    chart->legend()->show();

    QDateTimeAxis* axisX = new QDateTimeAxis();
    axisX->setFormat("MMM dd");
    chart->addAxis(axisX, Qt::AlignBottom);
    macdLine->attachAxis(axisX);
    signalLine->attachAxis(axisX);

    QValueAxis* axisY = new QValueAxis();
    chart->addAxis(axisY, Qt::AlignLeft);
    macdLine->attachAxis(axisY);
    signalLine->attachAxis(axisY);

    chart->setTitle("MACD");
    chart->legend()->show();
    chart->setBackgroundBrush(QBrush(QColor("#0d1117")));
    chart->setPlotAreaBackgroundBrush(QBrush(QColor("#0d1117")));
    chart->setPlotAreaBackgroundVisible(true);
    QPen gridPen(QColor("#222"));
    chart->axes(Qt::Horizontal).first()->setGridLinePen(gridPen);
    chart->axes(Qt::Vertical).first()->setGridLinePen(gridPen);
    chart->axes(Qt::Horizontal).first()->setLinePen(QPen(QColor("#444")));
    chart->axes(Qt::Vertical).first()->setLinePen(QPen(QColor("#444")));
    chart->axes(Qt::Horizontal).first()->setLabelsColor(QColor("#666"));
    chart->axes(Qt::Vertical).first()->setLabelsColor(QColor("#666"));
    chart->setTitleBrush(QBrush(QColor("#90caf9")));

    QChartView* subplot = new QChartView(chart, m_splitter);
    subplot->setRenderHint(QPainter::Antialiasing);
    m_splitter->addWidget(subplot);
    m_subplots.insert("MACD", subplot);
}

void ChartPanel::exportToPng(const QString& filePath) {
    QPixmap pixmap = m_chartView->grab();
    pixmap.save(filePath, "PNG");
    qDebug() << "Exported PNG to:" << filePath;
}

void ChartPanel::exportToCsv(const QString& filePath) {
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qWarning() << "Cannot open file for CSV export:" << filePath;
        return;
    }
    QTextStream out(&file);
    out << "timestamp,open,high,low,close,volume\n";
    for (const auto& candle : m_lastCandles) {
        QDateTime dt = QDateTime::fromMSecsSinceEpoch(candle.timestamp);
        out << dt.toString(Qt::ISODate) << ","
            << candle.open << ","
            << candle.high << ","
            << candle.low << ","
            << candle.close << ","
            << candle.volume << "\n";
    }
    file.close();
    qDebug() << "Exported CSV to:" << filePath;
}

bool ChartPanel::eventFilter(QObject* obj, QEvent* event) {
    if (obj == m_chartView || obj == m_chartView->viewport()) {
        if (event->type() == QEvent::MouseButtonPress) {
            auto* e = static_cast<QMouseEvent*>(event);
            if (e->button() == Qt::LeftButton) {
                m_dragging = true;
                m_lastMousePos = e->pos();
                return true;
            }
        }
        if (event->type() == QEvent::MouseMove) {
            auto* e = static_cast<QMouseEvent*>(event);
            if (m_dragging) {
                int dx = e->pos().x() - m_lastMousePos.x();
                int dy = e->pos().y() - m_lastMousePos.y();
                m_chartView->chart()->scroll(-dx, dy);

                m_lastMousePos = e->pos();
                return true;
            }
        }
        if (event->type() == QEvent::MouseButtonRelease) {
            auto* e = static_cast<QMouseEvent*>(event);
            if (e->button() == Qt::LeftButton) {
                m_dragging = false;
                return true;
            }
        }
        if (event->type() == QEvent::Wheel) {
            auto* e = static_cast<QWheelEvent*>(event);
            if (e->angleDelta().y() > 0)
                m_chartView->chart()->zoom(1.1);
            else
                m_chartView->chart()->zoom(0.9);
            return true;
        }
    }
    return QWidget::eventFilter(obj, event);
}