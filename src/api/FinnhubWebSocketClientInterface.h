#pragma once
#include <QObject>

class FinnhubWebSocketClientInterface : public QObject {
    Q_OBJECT
   public:
    explicit FinnhubWebSocketClientInterface(QObject* parent = nullptr) : QObject(parent) {
    }
    virtual ~FinnhubWebSocketClientInterface() = default;

    virtual void connectToServer() = 0;
    virtual void subscribeSymbol(const QString& symbol) = 0;
    virtual void unsubscribeSymbol(const QString& symbol) = 0;

   signals:
    void messageReceived(const QString& symbol, double price, long long timestamp, double volume);
    void errorOccurred(const QString& errorString);
};