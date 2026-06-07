#ifndef NEWSPANEL_H
#define NEWSPANEL_H
#include <QComboBox>
#include <QGroupBox>
#include <QListWidget>
#include <QVBoxLayout>
#include <QWidget>

#include "../db/Models.h"

class NewsPanel : public QWidget {
    Q_OBJECT
   public:
    explicit NewsPanel(QWidget* parent = nullptr);

   public slots:
    void onNewsReady(const CompanyNews& news);
    void clearNews();

   private slots:
    void onFilterChanged(const QString& source);

   private:
    QListWidget* m_newsList = nullptr;
    QComboBox* m_sourceFilter = nullptr;
    QList<CompanyNews> m_allNews;

    void refreshList();
};
#endif