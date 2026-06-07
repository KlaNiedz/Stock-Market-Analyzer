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

/**
 * @class YahooFinanceClient
 * @brief Implementation of Yahoo Finance API client.
 *
 * Provides methods to fetch historical candlestick data from
 * the Yahoo Finance API and emit signals when data is received.
 */
class YahooFinanceClient : public YahooFinanceClientInterface {
    Q_OBJECT
   public:
    /**
     * @brief Constructs a YahooFinanceClient instance.
     * @param parent Optional pointer to the parent QObject.
     */
    explicit YahooFinanceClient(QObject* parent = nullptr);

    /**
     * @brief Fetches historical candlestick data for a stock symbol.
     *
     * Initiates an asynchronous request to retrieve data for the specified
     * date range and interval.
     *
     * @param ticker The stock ticker symbol (e.g., "AAPL").
     * @param start Start date-time for the historical range.
     * @param end End date-time for the historical range.
     * @param interval Data resolution interval (e.g., "1d", "5d", "1mo", "3mo").
     * Defaults to "1d".
     */
    void fetchHistoricalData(const QString& ticker, const QDateTime& start, const QDateTime& end,
                             const QString& interval = "1d");

   private:
    /**
     * @brief Builds a properly formatted HTTP request for the Yahoo Finance API.
     * @param ticker The stock ticker symbol.
     * @param start Start date-time for the range.
     * @param end End date-time for the range.
     * @param interval Data resolution interval.
     * @return QNetworkRequest ready to send.
     */
    QNetworkRequest buildRequest(const QString& ticker, const QDateTime& start,
                                 const QDateTime& end, const QString& interval);

    /**
     * @brief Normalizes a ticker symbol for API requests.
     * @param rawTicker The raw ticker symbol.
     * @return Normalized ticker symbol.
     */
    QString normalizeTicker(const QString& rawTicker);

    QNetworkAccessManager* manager;  ///< Network access manager for HTTP requests
    const QString ROOT_URL =
        "https://query1.finance.yahoo.com/v8/finance/chart/";  ///< Yahoo Finance
                                                               ///< API base URL
};