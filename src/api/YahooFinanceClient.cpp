#include "YahooFinanceClient.h"

#include <QDate>
#include <QNetworkReply>
#include <QUrlQuery>

YahooFinanceClient::YahooFinanceClient(QObject* parent)
    : YahooFinanceClientInterface(parent), manager(new QNetworkAccessManager(this)) {
}

QNetworkRequest YahooFinanceClient::buildRequest(const QString& ticker, const QDateTime& start,
                                                 const QDateTime& end, const QString& interval) {
    QUrl url(ROOT_URL + normalizeTicker(ticker));

    long long p1 = start.toSecsSinceEpoch();
    long long p2 = end.toSecsSinceEpoch();

    QUrlQuery params;
    params.addQueryItem("period1", QString::number(p1));
    params.addQueryItem("period2", QString::number(p2));
    params.addQueryItem("interval", interval);
    url.setQuery(params);
    QNetworkRequest request(url);
    return request;
}

QString YahooFinanceClient::normalizeTicker(const QString& rawTicker) {
    if (!rawTicker.contains("-")) {
        return rawTicker.toUpper();
    }
    return rawTicker.toUpper();
}

void YahooFinanceClient::fetchHistoricalData(const QString& ticker, const QDateTime& start,
                                             const QDateTime& end, const QString& interval) {
    // 1. Initiate Request
    QNetworkReply* reply = manager->get(buildRequest(ticker, start, end, interval));

    // 2. Connect finished signal
    connect(reply, &QNetworkReply::finished, this, [this, reply, ticker]() {
        // when repsone comes
        if (reply->error() == QNetworkReply::NoError) {
            // 3. Read Data
            QJsonDocument document = QJsonDocument::fromJson(reply->readAll());
            emit historicalDataReceived(ticker, document.object());
        } else {
            qWarning() << "Failed to send request (client): " << reply->errorString();
            emit error(reply->errorString());
        }
        // 4. Cleanup
        reply->deleteLater();
    });
}
