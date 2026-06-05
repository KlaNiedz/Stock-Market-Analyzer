#ifndef HTOOLBAR_H
#define HTOOLBAR_H
#include <QToolBar>
#include <QComboBox>
#include <QButtonGroup>

class HToolBar : public QToolBar {
    Q_OBJECT
    public:
        explicit HToolBar(QWidget* parent = nullptr);
    signals:
        void instrumentChanged(const QString& symbol);
        void intervalChanged(const QString& interval);
        void rangeChanged(const QString& range);
    private:
        QComboBox* m_instrumentCombo = nullptr;
        QButtonGroup* m_intervalGroup = nullptr;
        QButtonGroup* m_rangeGroup = nullptr;
        };
#endif
