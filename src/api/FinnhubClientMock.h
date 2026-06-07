#pragma once
#include <QNetworkAccessManager>

#include "FinnhubClientInterface.h"

/**
 * @class FinnhubClientMock
 * @brief Mock implementation of FinnhubClientInterface for testing.
 *
 * Provides a test double that tracks fetch requests and allows
 * simulation of API responses for unit testing.
 */
class FinnhubClientMock : public FinnhubClientInterface {
    Q_OBJECT

   public:
    /**
     * @brief Constructs a FinnhubClientMock.
     * @param parent Optional pointer to the parent QObject.
     */
    explicit FinnhubClientMock(QObject* parent = nullptr) : FinnhubClientInterface(parent) {
    }

    QStringList fetchQuoteSymbols;  ///< List of symbols for which fetchQuote was called
    QStringList fetchNewsSymbols;   ///< List of symbols for which fetchCompanyNews
                                    ///< was called

    /**
     * @brief Records a fetchQuote call (simulated).
     * @param symbol The requested symbol.
     */
    virtual void fetchQuote(const QString& symbol) override {
        fetchQuoteSymbols.append(symbol);
    };

    /**
     * @brief Records a fetchCompanyNews call (simulated).
     * @param symbol The requested symbol.
     */
    virtual void fetchCompanyNews(const QString& symbol) override {
        fetchNewsSymbols.append(symbol);
    };

    /**
     * @brief Simulates receiving a quote response.
     * @param symbol The stock symbol.
     * @param data The JSON quote data to emit.
     */
    void simulateQuoteResponse(const QString& symbol, const QJsonObject& data) {
        emit quoteReceived(symbol, data);
    };

    /**
     * @brief Simulates receiving a company news response.
     * @param symbol The stock symbol.
     * @param data The JSON news array to emit.
     */
    void simulateComapanyNewsReceived(const QString& symbol, const QJsonArray& data) {
        emit comapanyNewsReceived(symbol, data);
    };

    /**
     * @brief Simulates an error.
     * @param errorString The error message to emit.
     */
    void simulateError(const QString& errorString) {
        emit error(errorString);
    };

    /**
     * @brief Checks if a quote was fetched for a specific symbol.
     * @param symbol The symbol to check.
     * @return true if fetchQuote was called with this symbol.
     */
    bool wasQuoteFetched(const QString& symbol) const {
        return fetchQuoteSymbols.contains(symbol);
    }

    bool wasNewsFetched(const QString& symbol) const {
        return fetchNewsSymbols.contains(symbol);
    }
};