#ifndef CHARTPANEL_H
#define CHARTPANEL_H
#include "../db/Models.h"
#include <QChartView>
#include <QSplitter>
#include <QWidget>
#include <QLineSeries>
#include <QVBoxLayout>

class ChartPanel : public QWidget {
    Q_OBJECT
    public:
        enum class OverlayType { SMA20, SMA50, EMA20, MACD };
        explicit ChartPanel(QWidget* parent = nullptr);
        void addOverlay(const OverlayType& symbol);
        void removeOverlay(const OverlayType& symbol);
        void addSubplot(const QString& symbol);
        void removeSubplot(const QString& symbol);
        void exportToPng(const QString& filePath);
        void exportToCsv(const QString& filePath);
    public slots:
        void onHistoricalDataReady(const HistoricalData& data);
        void onMacdToggled(bool enabled);
    private:
        bool m_macdActive = false;
        QSet<OverlayType> m_activeOverlays;
        QChartView* m_chartView = nullptr;
        QSplitter* m_splitter = nullptr;
        QMap<QString, QChartView*> m_subplots;
        QMap<OverlayType, QLineSeries*> m_overlays;
        QList<double> m_closePrices;
        QList<qint64> m_timestamps;
        QList<Candlestick> m_lastCandles;
        QPoint m_lastMousePos;
        bool m_dragging = false;
    protected:
        bool eventFilter(QObject* obj, QEvent* event) override;
    };
#endif
