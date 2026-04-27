#pragma once
#include "FinnhubClientInterface.h"
#include <QNetworkAccessManager>

class FinnhubClientMock : public FinnhubClientInterface {
    Q_OBJECT

    public:
        explicit FinnhubClientMock(QObject* parent = nullptr) : FinnhubClientInterface(parent){}

        QStringList fetchQuoteSymbols;
        QStringList fetchNewsSymbols;


        virtual void fetchQuote(const QString& symbol) override {
            fetchQuoteSymbols.append(symbol);
        };
        virtual void fetchNews(const QString& symbol) override {
            fetchNewsSymbols.append(symbol);
            
        };

        void simulateQuoteResponse(const QString& symbol, const QJsonObject& data){
            emit quoteReceived(symbol, data);
        };
        void newsReceived(const QString& symbol, const QJsonArray& data){
            emit newsReceived(symbol, data);
        };
        void simulateError(const QString& errorString){
            emit error(errorString);
        };

        bool wasQuoteFetched(const QString& symbol) const {
        return fetchQuoteSymbols.contains(symbol);
        }

        
};