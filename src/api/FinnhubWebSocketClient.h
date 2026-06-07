#pragma once
#include <QNetworkAccessManager>
#include <QWebSocket>

#include "FinnhubWebSocketClientInterface.h"

/**
 * @class FinnhubWebSocketClient
 * @brief Implementation of Finnhub WebSocket client.
 *
 * Manages WebSocket connections to Finnhub for real-time stock price
 * streaming and emits signals when price updates are received.
 */
class FinnhubWebSocketClient : public FinnhubWebSocketClientInterface {
    Q_OBJECT
   public:
    /**
     * @brief Constructs a FinnhubWebSocketClient with an API key.
     * @param apiKey The Finnhub API key for authentication.
     * @param parent Optional pointer to the parent QObject.
     */
    FinnhubWebSocketClient(const QString& apiKey, QObject* parent = nullptr);

    /**
     * @brief Establishes a connection to the Finnhub WebSocket server.
     */
    void connectToServer();

    /**
     * @brief Subscribes to real-time price updates for a stock symbol.
     * @param symbol The stock ticker symbol (e.g., "AAPL").
     */
    void subscribeSymbol(const QString& symbol);

    /**
     * @brief Unsubscribes from real-time price updates for a stock symbol.
     * @param symbol The stock ticker symbol to unsubscribe from.
     */
    void unsubscribeSymbol(const QString& symbol);

   private slots:
    /**
     * @brief Handles the WebSocket connection established event.
     */
    void onConnected();

    /**
     * @brief Handles incoming text messages from the WebSocket.
     * @param message The received message string.
     */
    void onTextMessageReceived(const QString& message);

    /**
     * @brief Handles WebSocket errors.
     * @param error The socket error type.
     */
    void onError(QAbstractSocket::SocketError error);

   private:
    QWebSocket* webSocket;  ///< WebSocket connection
    QString apiKey;         ///< Finnhub API authentication key
};