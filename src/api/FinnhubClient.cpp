#include "FinnhubClient.h"
#include <QDate>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkReply>
#include <QUrlQuery>

FinnhubClient::FinnhubClient(const QString& key, QObject* parent)
    : FinnhubClientInterface(parent), manager(new QNetworkAccessManager(this)), apiKey(key) {
}

QNetworkRequest FinnhubClient::buildRequest(const QString& endpoint, const QUrlQuery& params) {
    QUrl url(ROOT_URL + endpoint);
    url.setQuery(params);
    QNetworkRequest request(url);
    return request;
}

void FinnhubClient::sendRequest(const QString& endpoint, const QUrlQuery& params,
                                Callback onSuccess) {
    // 1. Initiate Request
    QNetworkReply* reply = manager->get(buildRequest(endpoint, params));

    // 2. Connect finished signal
    connect(reply, &QNetworkReply::finished, this, [this, reply, onSuccess]() {
        // when repsone comes
        if (reply->error() == QNetworkReply::NoError) {
            // 3. Read Data
            QJsonDocument document = QJsonDocument::fromJson(reply->readAll());
            onSuccess(document);
        } else {
            qWarning() << "Failed to send request (client): " << reply->errorString();
            emit error(reply->errorString());
        }
        // 4. Cleanup
        reply->deleteLater();
    });
}

void FinnhubClient::fetchQuote(const QString& symbol) {
    qDebug() << "FetchQuote";
    QUrlQuery params;
    params.addQueryItem("symbol", symbol);
    params.addQueryItem("token", apiKey);

    sendRequest("/quote", params, [this, symbol](const QJsonDocument& doc) {
        qDebug() << "quoteReceived";
        emit quoteReceived(symbol, doc.object());
    });
}

void FinnhubClient::fetchCompanyNews(const QString& symbol) {
    QUrlQuery params;
    params.addQueryItem("symbol", symbol);
    params.addQueryItem("token", apiKey);
    params.addQueryItem("from", QDate::currentDate().addDays(-7).toString("yyyy-MM-dd"));
    params.addQueryItem("to", QDate::currentDate().toString("yyyy-MM-dd"));

    sendRequest("/company-news", params, [this, symbol](const QJsonDocument& doc) {
        emit comapanyNewsReceived(symbol, doc.array());
    });
}