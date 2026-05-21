#pragma once
#include <QNetworkAccessManager>

class YahooFinanceClientInterface : public QObject {
    Q_OBJECT

   public:
    explicit YahooFinanceClientInterface(QObject* parent = nullptr) : QObject(parent){};
    virtual ~YahooFinanceClientInterface() = default;

    virtual void fetchHistoricalData(const QString& ticker, const QDateTime& start,
                                     const QDateTime& end, const QString& interval = "1d") = 0;

   signals:
    void historicalDataReceived(const QString& symbol, const QJsonObject& data);
    void error(const QString& errorString);
};
