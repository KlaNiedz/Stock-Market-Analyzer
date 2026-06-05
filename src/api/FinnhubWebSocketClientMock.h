#pragma once
#include <QNetworkAccessManager>
#include <QWebSocket>

#include "FinnhubWebSocketClientInterface.h"

/**
 * @class FinnhubWebSocketClientMock
 * @brief Mock implementation of FinnhubWebSocketClientInterface for testing.
 *
 * Provides a test double that tracks subscription requests and allows
 * simulation of WebSocket messages for unit testing.
 */
class FinnhubWebSocketClientMock : public FinnhubWebSocketClientInterface {
  Q_OBJECT

 public:
  /**
   * @brief Constructs a FinnhubWebSocketClientMock.
   * @param parent Optional pointer to the parent QObject.
   */
  explicit FinnhubWebSocketClientMock(QObject* parent = nullptr)
      : FinnhubWebSocketClientInterface(parent) {}

  QStringList subscribedSymbols;  ///< List of currently subscribed symbols
  bool isConnected;               ///< Flag tracking connection status

  /**
   * @brief Simulates connecting to the WebSocket server.
   *
   * Sets isConnected to true to simulate a successful connection.
   */
  void connectToServer() { isConnected = true; }

  /**
   * @brief Records a subscription request.
   * @param symbol The symbol to subscribe to.
   */
  virtual void subscribeSymbol(const QString& symbol) {
    if (!subscribedSymbols.contains(symbol)) {
      subscribedSymbols.append(symbol);
    }
  }

  /**
   * @brief Records an unsubscription request.
   * @param symbol The symbol to unsubscribe from.
   */
  virtual void unsubscribeSymbol(const QString& symbol) {
    subscribedSymbols.removeAll(symbol);
  }

  /**
   * @brief Simulates receiving a real-time message.
   * @param symbol The stock symbol.
   * @param price The current price.
   * @param timestamp The message timestamp.
   * @param volume The trading volume.
   */
  void simulateMessageReceived(const QString& symbol, double price,
                               long long timestamp, double volume) {
    emit messageReceived(symbol, price, timestamp, volume);
  }

  /**
   * @brief Simulates an error occurrence.
   * @param errorString The error message to emit.
   */
  void simulateErrorOccurred(const QString& errorString) {
    emit errorOccurred(errorString);
  }
};