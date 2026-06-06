#include "HToolBar.h"
#include <QPushButton>
#include <algorithm>


HToolBar::HToolBar(QWidget* parent) : QToolBar(parent), m_instrumentCombo(new QComboBox),
m_intervalGroup(new QButtonGroup), m_rangeGroup(new QButtonGroup) {

    m_instrumentCombo->addItem("BTC-USD");
    m_instrumentCombo->addItem("ETH-USD");
    m_instrumentCombo->addItem("AAPL");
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
