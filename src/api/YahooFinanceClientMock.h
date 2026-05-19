#pragma once
#include <QNetworkAccessManager>

#include "YahooFinanceClientInterface.h"

class YahooFinanceClientMock : public YahooFinanceClientInterface {
    Q_OBJECT

   public:
    explicit YahooFinanceClientMock(QObject* parent = nullptr)
        : YahooFinanceClientInterface(parent) {
    }

    QStringList fetchHistoricalDataSymbols;
    QStringList fetchNewsSymbols;

    virtual void fetchHistoricalData(const QString& symbol) override {
        fetchHistoricalDataSymbols.append(symbol);
    };

    void simulateHistoricalDataResponse(const QString& symbol, const QJsonObject& data) {
        emit historicalDataReceived(symbol, data);
    };

    void simulateError(const QString& errorString) {
        emit error(errorString);
    };

    bool wasHistoricalDataFetched(const QString& symbol) const {
        return fetchHistoricalDataSymbols.contains(symbol);
    }
};