#pragma once
#include <QNetworkAccessManager>
#include "FinnhubClientInterface.h"

class FinnhubClient : public FinnhubClientInterface {
    Q_OBJECT

    public:
        explicit FinnhubClient(const QString& apiKey, QObject* parent = nullptr);
        void fetchQuote(const QString& symbol) override;
        void fetchNews(const QString& symbol) override;

    private:
        using Callback = std::function<void(const QJsonDocument&)>;

        void sendRequest(const QString& endpoint,
                        const QUrlQuery& params,
                        Callback onSuccess);

        QNetworkRequest buildRequest(const QString& endpoint,
                                    const QUrlQuery& params);

        QNetworkAccessManager* manager;
        QString apiKey;
        const QString ROOT_URL = "https://finnhub.io/api/v1";
        
};
