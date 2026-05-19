// YahooFinanceClient.h
#pragma once

#include <QDateTime>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QObject>

#include "YahooFinanceClientInterface.h"

class YahooFinanceClient : public YahooFinanceClientInterface {
    Q_OBJECT
   public:
    explicit YahooFinanceClient(QObject* parent = nullptr);

    // Główna metoda do wywołania z DataService
    void fetchHistoricalData(const QString& ticker, const QDateTime& start, const QDateTime& end,
                             const QString& interval = "1d");

   private:
    QNetworkAccessManager* manager;
    const QString ROOT_URL = "https://query1.finance.yahoo.com/v8/finance/chart/";
    QNetworkRequest buildRequest(const QString& ticker, const QDateTime& start,
                                 const QDateTime& end, const QString& interval);
    QString normalizeTicker(const QString& rawTicker);
};