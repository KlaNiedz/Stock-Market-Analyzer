#include "NewsPanel.h"
#include <QLabel>

NewsPanel::NewsPanel(QWidget* parent) : QWidget(parent) {
    auto* layout = new QVBoxLayout(this);
    auto* group = new QGroupBox("Wiadomości", this);
    auto* groupLayout = new QVBoxLayout(group);

    m_sourceFilter = new QComboBox(this);
    m_sourceFilter->addItem("Wszystkie");
    groupLayout->addWidget(m_sourceFilter);

    m_newsList = new QListWidget(this);
    m_newsList->setWordWrap(true);
    groupLayout->addWidget(m_newsList);

    group->setLayout(groupLayout);
    layout->addWidget(group);

    connect(m_sourceFilter, &QComboBox::currentTextChanged,
            this, &NewsPanel::onFilterChanged);
}

void NewsPanel::onNewsReady(const CompanyNews& news) {
    m_allNews.append(news);

    if (m_sourceFilter->findText(news.source) == -1)
        m_sourceFilter->addItem(news.source);

    refreshList();
}

void NewsPanel::clearNews() {
    m_allNews.clear();
    m_newsList->clear();
    m_sourceFilter->clear();
    m_sourceFilter->addItem("Wszystkie");
}

void NewsPanel::onFilterChanged([[maybe_unused]] const QString& source) {
    refreshList();
}

void NewsPanel::refreshList() {
    m_newsList->clear();
    const QString filter = m_sourceFilter->currentText();

    for (const auto& news : m_allNews) {
        if (filter != "Wszystkie" && news.source != filter) continue;

        QString text = QString("[%1]\n%2").arg(news.source, news.headline);
        auto* item = new QListWidgetItem(text, m_newsList);
        item->setToolTip(news.summary);
        item->setData(Qt::UserRole, news.url);
    }
}