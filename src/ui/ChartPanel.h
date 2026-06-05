#ifndef CHARTPANEL_H
#define CHARTPANEL_H
#include <QChartView>
#include <QSplitter>
#include <QWidget>
#include <QLineSeries>
#include <QVBoxLayout>

class ChartPanel : public QWidget {
    Q_OBJECT
    public:
        enum class OverlayType { MA20, MA50, Bollinger };
        explicit ChartPanel(QWidget* parent = nullptr);
        void addOverlay(const OverlayType& symbol);
        void removeOverlay(const OverlayType& symbol);
        void addSubplot(const QString& symbol);
        void removeSubplot(const QString& symbol);
    private:
        QChartView* m_chartView = nullptr;
        QSplitter* m_splitter = nullptr;
        QMap<QString, QChartView*> m_subplots;
        QMap<OverlayType, QLineSeries*> m_overlays;
    };
#endif
