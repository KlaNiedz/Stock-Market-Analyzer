#pragma once
#include <QNetworkAccessManager>
#include <QWebSocket>

#include "FinnhubWebSocketClientInterface.h"

class FinnhubWebSocketClient : public FinnhubWebSocketClientInterface {
    Q_OBJECT
   public:
    FinnhubWebSocketClient(const QString& apiKey, QObject* parent = nullptr);

    void connectToServer();
    void subscribeSymbol(const QString& symbol);
    void unsubscribeSymbol(const QString& symbol);

   private slots:
    void onConnected();
    void onTextMessageReceived(const QString& message);
    void onError(QAbstractSocket::SocketError error);

   private:
    QWebSocket* webSocket;
    QString apiKey;
};