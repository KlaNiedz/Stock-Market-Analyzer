#include "HToolBar.h"

#include <QPushButton>
#include <algorithm>

HToolBar::HToolBar(QWidget* parent)
    : QToolBar(parent),
      m_instrumentCombo(new QComboBox),
      m_intervalGroup(new QButtonGroup),
      m_rangeGroup(new QButtonGroup) {
    m_instrumentCombo->addItem("BTC-USD");
    m_instrumentCombo->addItem("ETH-USD");
    m_instrumentCombo->addItem("SOL-USD");
    m_instrumentCombo->addItem("XRP-USD");
    m_instrumentCombo->addItem("BNB-USD");

    m_instrumentCombo->addItem("AAPL");
    m_instrumentCombo->addItem("TSLA");
    m_instrumentCombo->addItem("GOOGL");
    m_instrumentCombo->addItem("MSFT");
    m_instrumentCombo->addItem("NVDA");
    m_instrumentCombo->addItem("AMZN");
    addWidget(m_instrumentCombo);

    addSeparator();

    const QStringList intervals = {"1m", "5m", "1h", "1d", "1W"};
    std::ranges::for_each(intervals, [this](const QString& label) {
        auto* button = new QPushButton(label, this);
        m_intervalGroup->addButton(button);
        addWidget(button);
        button->setCheckable(true);
    });

    addSeparator();

    const QStringList ranges = {"1D", "5D", "1M", "5M", "1R"};
    std::ranges::for_each(ranges, [this](const QString& label) {
        auto* button = new QPushButton(label, this);
        m_rangeGroup->addButton(button);
        addWidget(button);
        button->setCheckable(true);
    });

    addSeparator();

    m_priceLabel = new QLabel("-");
    m_changeLabel = new QLabel("-");
    m_openLabel = new QLabel("-");
    m_highLabel = new QLabel("-");
    m_lowLabel = new QLabel("-");
    m_prevCloseLabel = new QLabel("-");

    addWidget(new QLabel(" Cena: "));
    addWidget(m_priceLabel);

    addWidget(new QLabel(" | Zmiana: "));
    addWidget(m_changeLabel);

    addWidget(new QLabel(" | O: "));
    addWidget(m_openLabel);

    addWidget(new QLabel(" | H: "));
    addWidget(m_highLabel);

    addWidget(new QLabel(" | L: "));
    addWidget(m_lowLabel);

    addWidget(new QLabel(" | PC: "));
    addWidget(m_prevCloseLabel);

    connect(m_intervalGroup, &QButtonGroup::buttonClicked, this,
            [this](QAbstractButton* button) { emit intervalChanged(button->text()); });
    connect(m_rangeGroup, &QButtonGroup::buttonClicked, this,
            [this](QAbstractButton* button) { emit rangeChanged(button->text()); });
    connect(m_instrumentCombo, &QComboBox::currentTextChanged, this, &HToolBar::instrumentChanged);
}

void HToolBar::updateQuote(const Quote& q) {
    m_priceLabel->setText(QString::number(q.currentPrice, 'f', 2));

    QString sign = q.change > 0 ? "+" : "";
    m_changeLabel->setText(sign + QString::number(q.change, 'f', 2) + " (" + sign +
                           QString::number(q.percentChange, 'f', 2) + "%)");

    if (q.change > 0) {
        m_changeLabel->setStyleSheet("color: green; font-weight: bold;");
    } else if (q.change < 0) {
        m_changeLabel->setStyleSheet("color: red; font-weight: bold;");
    } else {
        m_changeLabel->setStyleSheet("");
    }

    m_openLabel->setText(QString::number(q.openPrice, 'f', 2));
    m_highLabel->setText(QString::number(q.highPrice, 'f', 2));
    m_lowLabel->setText(QString::number(q.lowPrice, 'f', 2));
    m_prevCloseLabel->setText(QString::number(q.previousClose, 'f', 2));
}