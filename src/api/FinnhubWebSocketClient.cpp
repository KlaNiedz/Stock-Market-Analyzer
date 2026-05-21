#include "FinnhubWebSocketClient.h"

#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

FinnhubWebSocketClient::FinnhubWebSocketClient(const QString& apiKey, QObject* parent)
    : FinnhubWebSocketClientInterface(parent),
      webSocket(new QWebSocket(QString(), QWebSocketProtocol::VersionLatest, this)),
      apiKey(apiKey) {
    connect(webSocket, &QWebSocket::connected, this, &FinnhubWebSocketClient::onConnected);
    connect(webSocket, &QWebSocket::textMessageReceived, this,
            &FinnhubWebSocketClient::onTextMessageReceived);
    connect(webSocket, SIGNAL(error(QAbstractSocket::SocketError)), this,
            SLOT(onError(QAbstractSocket::SocketError)));
}

void FinnhubWebSocketClient::connectToServer() {
    webSocket->open(QUrl(QStringLiteral("wss://ws.finnhub.io?token=%1").arg(apiKey)));
}

void FinnhubWebSocketClient::onConnected() {
    qDebug() << "WebSocket connected";
}

void FinnhubWebSocketClient::subscribeSymbol(const QString& symbol) {
    QString msg = QString(R"({"type":"subscribe", "symbol":"%1"})").arg(symbol);
    webSocket->sendTextMessage(msg);
}

void FinnhubWebSocketClient::unsubscribeSymbol(const QString& symbol) {
    if (webSocket && webSocket->isValid()) {
        QString msg = QString(R"({"type":"unsubscribe", "symbol":"%1"})").arg(symbol);
        webSocket->sendTextMessage(msg);
    }
}

void FinnhubWebSocketClient::onTextMessageReceived(const QString& message) {
    qDebug() << "Message received:" << message;
    const QJsonDocument doc = QJsonDocument::fromJson(message.toUtf8());
    if (!doc.isNull() && doc.isObject()) {
        QJsonObject jsonObj = doc.object();

        if (jsonObj.contains("data") && jsonObj["data"].isArray()) {
            QJsonArray dataArray = jsonObj["data"].toArray();
            for (const QJsonValue& value : dataArray) {
                if (value.isObject()) {
                    QJsonObject d = value.toObject();

                    QString symbol = d.value("s").toString();
                    double price = d.value("p").toDouble();
                    qint64 timestamp = d.value("t").toVariant().toLongLong();
                    double volume = d.value("v").toDouble();
                    emit messageReceived(symbol, price, timestamp, volume);
                }
            }
        }
    }
}

void FinnhubWebSocketClient::onError(QAbstractSocket::SocketError error) {
    qWarning() << "Failed to connect to websocket: " << error;
    emit errorOccurred(webSocket->errorString());
}