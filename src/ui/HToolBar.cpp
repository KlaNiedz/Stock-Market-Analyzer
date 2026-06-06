#include "HToolBar.h"
#include <QPushButton>
#include <algorithm>


HToolBar::HToolBar(QWidget* parent) : QToolBar(parent), m_instrumentCombo(new QComboBox),
m_intervalGroup(new QButtonGroup), m_rangeGroup(new QButtonGroup) {

        // Krypto
    m_instrumentCombo->addItem("BTC-USD");
    m_instrumentCombo->addItem("ETH-USD");
    m_instrumentCombo->addItem("SOL-USD");
    m_instrumentCombo->addItem("XRP-USD");
    m_instrumentCombo->addItem("BNB-USD");

    // Akcje US
    m_instrumentCombo->addItem("AAPL");
    m_instrumentCombo->addItem("TSLA");
    m_instrumentCombo->addItem("GOOGL");
    m_instrumentCombo->addItem("MSFT");
    m_instrumentCombo->addItem("NVDA");
    m_instrumentCombo->addItem("AMZN");
    addWidget(m_instrumentCombo);

    const QStringList intervals = {"1m", "5m", "1h", "1d", "1W"};
    std::ranges::for_each(intervals, [this](const QString& label) {
        auto* button = new QPushButton(label, this);
        m_intervalGroup->addButton(button);
        addWidget(button);
        button->setCheckable(true);
    });

    const QStringList ranges = {"1D", "5D", "1M", "5M", "1R"};
    std::ranges::for_each(ranges, [this](const QString& label) {
        auto* button = new QPushButton(label, this);
        m_rangeGroup->addButton(button);
        addWidget(button);
        button->setCheckable(true);
    });

    connect(m_intervalGroup, &QButtonGroup::buttonClicked,
        this, [this](QAbstractButton* button) {
            emit intervalChanged(button->text());
        });
    connect(m_rangeGroup, &QButtonGroup::buttonClicked,
        this, [this](QAbstractButton* button) {
            emit rangeChanged(button->text());
        });
    connect(m_instrumentCombo, &QComboBox::currentTextChanged,
        this, &HToolBar::instrumentChanged);
}
