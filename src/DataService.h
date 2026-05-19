#pragma once
// DataService.h
#include "api/FinnhubClientInterface.h"
#include "api/FinnhubWebSocketClientInterface.h"
#include "api/YahooFinanceClientInterface.h"
#include "db/DatabaseManagerInterface.h"
#include "db/Models.h"

class DataService : public QObject {
    Q_OBJECT
   public:
    DataService(DatabaseManagerInterface* db, FinnhubClientInterface* client,
                QObject* parent = nullptr);

    void fetchAndSaveQuote(const QString& symbol);
    void fetchAndSaveCompanyNews(const QString& symbol);
    void fetchAndSaveHistoricalData(const QString& symbol);

   signals:
    void quoteReady(const Quote& quote);
    void companyNewsReady(const CompanyNews& companyNews);
    void historicalDataReady(const HistoricalData& historicalData);
    void currentPriceReady(const CurrentPrice& currentPrice);
    void fetchError(const QString& error);

   private:
    void onQuoteReceived(const QString& symbol, const QJsonObject& json);
    void onComapnyNewsReceived(const QString& symbol, const QJsonArray& json);
    void onHistoricalDataReceived(const QString& symbol, const QJsonObject& json);
    void onMessageReceived(const QString& symbol, double price, long long timestamp);
    void onError(const QString& error);

    DatabaseManagerInterface* db_manager;
    FinnhubClientInterface* finnhub_client;
    YahooFinanceClientInterface* yahoo_finance_client;
    FinnhubWebSocketClientInterface* finnhub_websocket_client;
};