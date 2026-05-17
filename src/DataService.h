#pragma once
// DataService.h
#include "api/FinnhubClientInterface.h"
#include "db/DatabaseManagerInterface.h"
#include "db/Models.h"

class DataService : public QObject {
    Q_OBJECT
   public:
    DataService(DatabaseManagerInterface* db, FinnhubClientInterface* client,
                QObject* parent = nullptr);

    void fetchAndSaveQuote(const QString& symbol);
    void fetchAndSaveCompanyNews(const QString& symbol);

   signals:
    void quoteReady(const Quote& quote);
    void companyNewsReady(const CompanyNews& companyNews);
    void fetchError(const QString& error);

   private:
    void onQuoteReceived(const QString& symbol, const QJsonObject& json);
    void onComapnyNewsReceived(const QString& symbol, const QJsonObject& json);
    void onError(const QString& error);

    DatabaseManagerInterface* db_manager;
    FinnhubClientInterface* finnhub_client;
};