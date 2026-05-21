#pragma once
#include <QNetworkAccessManager>

#include "YahooFinanceClientInterface.h"

struct HistoricalRequestInfo {
    QString ticker;
    QDateTime start;
    QDateTime end;
    QString interval;
};

class YahooFinanceClientMock : public YahooFinanceClientInterface {
    Q_OBJECT

   public:
    explicit YahooFinanceClientMock(QObject* parent = nullptr)
        : YahooFinanceClientInterface(parent) {
    }

    QStringList fetchHistoricalDataSymbols;
    QList<HistoricalRequestInfo> historicalRequests;

    virtual void fetchHistoricalData(const QString& ticker, const QDateTime& start,
                                     const QDateTime& end,
                                     const QString& interval = "1d") override {
        fetchHistoricalDataSymbols.append(ticker);

        HistoricalRequestInfo info{ticker, start, end, interval};
        historicalRequests.append(info);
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