#pragma once
#include <QNetworkAccessManager>
#include <QWebSocket>

#include "FinnhubWebSocketClientInterface.h"

class FinnhubWebSocketClientMock : public FinnhubWebSocketClientInterface {
    Q_OBJECT
   public:
    explicit FinnhubWebSocketClientMock(QObject* parent = nullptr)
        : FinnhubWebSocketClientInterface(parent) {
    }

    QStringList subscribedSymbols;
    bool isConnected;

    void connectToServer() {
        isConnected = true;
    }
    virtual void subscribeSymbol(const QString& symbol) {
        if (!subscribedSymbols.contains(symbol)) {
            subscribedSymbols.append(symbol);
        }
    }
    virtual void unsubscribeSymbol(const QString& symbol) {
        subscribedSymbols.removeAll(symbol);
    }

    void simulateMessageReceived(const QString& symbol, double price, long long timestamp,
                                 double volume) {
        emit messageReceived(symbol, price, timestamp, volume);
    }
    void simulateErrorOccurred(const QString& errorString) {
        emit errorOccurred(errorString);
    }
};