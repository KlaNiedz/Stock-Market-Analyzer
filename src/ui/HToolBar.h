#ifndef HTOOLBAR_H
#define HTOOLBAR_H

#include <QButtonGroup>
#include <QComboBox>
#include <QLabel>
#include <QToolBar>

#include "db/Models.h"

class HToolBar : public QToolBar {
    Q_OBJECT

   public:
    explicit HToolBar(QWidget* parent = nullptr);

   public slots:
    void updateQuote(const Quote& quote);

   signals:
    void instrumentChanged(const QString& symbol);
    void intervalChanged(const QString& interval);
    void rangeChanged(const QString& range);

   private:
    QComboBox* m_instrumentCombo = nullptr;
    QButtonGroup* m_intervalGroup = nullptr;
    QButtonGroup* m_rangeGroup = nullptr;

    QLabel* m_priceLabel;
    QLabel* m_changeLabel;
    QLabel* m_openLabel;
    QLabel* m_highLabel;
    QLabel* m_lowLabel;
    QLabel* m_prevCloseLabel;
};

#endif