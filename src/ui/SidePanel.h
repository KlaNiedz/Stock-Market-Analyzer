#ifndef SIDEPANEL_H
#define SIDEPANEL_H
#include <QCheckBox>
#include <QGroupBox>
#include <QVBoxLayout>
#include <QWidget>

#include "../db/Models.h"

class SidePanel : public QWidget {
    Q_OBJECT
   public:
    explicit SidePanel(QWidget* parent = nullptr);

   signals:
    void overlayToggled(const QString& type, bool enabled);
    void exportPngRequested();
    void exportCsvRequested();

   private:
    QCheckBox* m_sma20 = nullptr;
    QCheckBox* m_sma50 = nullptr;
    QCheckBox* m_ema20 = nullptr;
    QCheckBox* m_macd = nullptr;
};
#endif