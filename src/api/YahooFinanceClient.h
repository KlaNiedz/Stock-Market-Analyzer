// YahooFinanceClient.h
#pragma once

#include "YahooFinanceClientInterface.h"

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QDateTime>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

class YahooFinanceClient : public YahooFinanceClientInterface
{
    Q_OBJECT
public:
    explicit YahooFinanceClient(QObject *parent = nullptr);

    // Główna metoda do wywołania z DataService
    void fetchHistoricalData(const QString& ticker, const QDateTime& start, const QDateTime& end, const QString& interval = "1d");

private:
    QNetworkAccessManager* manager;
    const QString ROOT_URL = "https://query1.finance.yahoo.com/v8/finance/chart/";
    QNetworkRequest buildRequest(const QString& ticker, const QDateTime& start, const QDateTime& end, const QString& interval);
    QString normalizeTicker(const QString& rawTicker);
};