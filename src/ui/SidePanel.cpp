#include "SidePanel.h"
#include <QPushButton>
#include <QVBoxLayout>

SidePanel::SidePanel(QWidget* parent) : QWidget(parent) {
    auto* layout = new QVBoxLayout(this);
    auto* group = new QGroupBox("Wskaźniki", this);
    auto* groupLayout = new QVBoxLayout(group);

    m_sma20 = new QCheckBox("● SMA(20)", this);
    m_sma50 = new QCheckBox("● SMA(50)", this);
    m_ema20 = new QCheckBox("● EMA(20)", this);
    m_macd  = new QCheckBox("MACD", this);

    m_sma20->setStyleSheet("color: blue;");
    m_sma50->setStyleSheet("color: orange;");
    m_ema20->setStyleSheet("color: purple;");


    auto* exportGroup = new QGroupBox("Eksport", this);
    auto* exportLayout = new QVBoxLayout(exportGroup);
    auto* pngButton = new QPushButton("Zapisz PNG", this);
    auto* csvButton = new QPushButton("Zapisz CSV", this);
    exportLayout->addWidget(pngButton);
    exportLayout->addWidget(csvButton);
    exportGroup->setLayout(exportLayout);
    layout->addWidget(exportGroup);

    connect(pngButton, &QPushButton::clicked, this, &SidePanel::exportPngRequested);
    connect(csvButton, &QPushButton::clicked, this, &SidePanel::exportCsvRequested);

    groupLayout->addWidget(m_sma20);
    groupLayout->addWidget(m_sma50);
    groupLayout->addWidget(m_ema20);
    groupLayout->addWidget(m_macd);
    group->setLayout(groupLayout);
    layout->addWidget(group);
    layout->addStretch();

    const auto connectCheckbox = [this](QCheckBox* cb, const QString& name) {
        connect(cb, &QCheckBox::toggled, this, [this, name](bool checked) {
            emit overlayToggled(name, checked);
        });
    };

    connectCheckbox(m_sma20, "SMA20");
    connectCheckbox(m_sma50, "SMA50");
    connectCheckbox(m_ema20, "EMA20");
    connectCheckbox(m_macd,  "MACD");
}