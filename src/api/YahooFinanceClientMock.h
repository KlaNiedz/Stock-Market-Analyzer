#pragma once
#include <QNetworkAccessManager>

#include "YahooFinanceClientInterface.h"

/**
 * @struct HistoricalRequestInfo
 * @brief Stores information about a historical data request.
 *
 * Used to track and verify historical data fetch requests in testing.
 */
struct HistoricalRequestInfo {
    QString ticker;    ///< The requested stock ticker
    QDateTime start;   ///< Start date-time of the range
    QDateTime end;     ///< End date-time of the range
    QString interval;  ///< The requested interval
};

/**
 * @class YahooFinanceClientMock
 * @brief Mock implementation of YahooFinanceClientInterface for testing.
 *
 * Provides a test double that records historical data requests and allows
 * simulation of API responses for unit testing.
 */
class YahooFinanceClientMock : public YahooFinanceClientInterface {
    Q_OBJECT

   public:
    /**
     * @brief Constructs a YahooFinanceClientMock.
     * @param parent Optional pointer to the parent QObject.
     */
    explicit YahooFinanceClientMock(QObject* parent = nullptr)
        : YahooFinanceClientInterface(parent) {
    }

    QStringList fetchHistoricalDataSymbols;           ///< List of symbols for which
                                                      ///< fetchHistoricalData was called
    QList<HistoricalRequestInfo> historicalRequests;  ///< List of all historical data requests made

    /**
     * @brief Records a fetchHistoricalData call (simulated).
     * @param ticker The requested stock ticker.
     * @param start Start date-time of the range.
     * @param end End date-time of the range.
     * @param interval The requested time interval.
     */
    virtual void fetchHistoricalData(const QString& ticker, const QDateTime& start,
                                     const QDateTime& end,
                                     const QString& interval = "1d") override {
        fetchHistoricalDataSymbols.append(ticker);

        HistoricalRequestInfo info{ticker, start, end, interval};
        historicalRequests.append(info);
    };

    /**
     * @brief Simulates receiving historical data response.
     * @param symbol The stock symbol.
     * @param data The JSON historical data to emit.
     */
    void simulateHistoricalDataResponse(const QString& symbol, const QJsonObject& data) {
        emit historicalDataReceived(symbol, data);
    };

    /**
     * @brief Simulates an error.
     * @param errorString The error message to emit.
     */
    void simulateError(const QString& errorString) {
        emit error(errorString);
    };

    /**
     * @brief Checks if historical data was fetched for a specific symbol.
     * @param symbol The symbol to check.
     * @return true if fetchHistoricalData was called with this symbol.
     */
    bool wasHistoricalDataFetched(const QString& symbol) const {
        return fetchHistoricalDataSymbols.contains(symbol);
    }
};