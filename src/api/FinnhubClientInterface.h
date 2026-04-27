#pragma once
#include <QNetworkAccessManager>

class FinnhubClientInterface : public QObject {
    Q_OBJECT

    public:
        explicit FinnhubClientInterface(QObject* parent = nullptr) : QObject(parent) {};
        virtual ~FinnhubClientInterface() = default;
        
        virtual void fetchQuote(const QString& symbol) = 0;
        virtual void fetchNews(const QString& symbol) = 0;


    signals:
        void quoteReceived(const QString& symbol, const QJsonObject& data);
        void newsReceived(const QString& symbol, const QJsonArray& data);
        void error(const QString& errorString);
        
};
