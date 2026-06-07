#pragma once
#include <QObject>

/**
 * @class FinnhubWebSocketClientInterface
 * @brief Abstract interface for Finnhub WebSocket client operations.
 *
 * Defines the methods for establishing WebSocket connections and
 * subscribing to real-time stock price updates.
 */
class FinnhubWebSocketClientInterface : public QObject {
    Q_OBJECT
   public:
    /**
     * @brief Constructs a FinnhubWebSocketClientInterface.
     * @param parent Optional pointer to the parent QObject.
     */
    explicit FinnhubWebSocketClientInterface(QObject* parent = nullptr) : QObject(parent) {
    }

    /**
     * @brief Virtual destructor for proper cleanup of derived classes.
     */
    virtual ~FinnhubWebSocketClientInterface() = default;

    /**
     * @brief Establishes a connection to the Finnhub WebSocket server.
     *
     * Connects to the Finnhub WebSocket endpoint for real-time data streaming.
     */
    virtual void connectToServer() = 0;

    /**
     * @brief Subscribes to real-time price updates for a stock symbol.
     *
     * Sends a subscription message for the specified symbol.
     * Messages will be emitted via the messageReceived signal.
     *
     * @param symbol The stock ticker symbol to stream (e.g., "AAPL").
     */
    virtual void subscribeSymbol(const QString& symbol) = 0;

    /**
     * @brief Unsubscribes from real-time price updates for a stock symbol.
     *
     * Stops streaming updates for the specified symbol.
     *
     * @param symbol The stock ticker symbol to unsubscribe from.
     */
    virtual void unsubscribeSymbol(const QString& symbol) = 0;

   signals:
    /**
     * @brief Signal emitted when a real-time price message is received.
     * @param symbol The stock symbol.
     * @param price The current price.
     * @param timestamp The message timestamp (in milliseconds).
     * @param volume The trading volume.
     */
    void messageReceived(const QString& symbol, double price, long long timestamp, double volume);

    /**
     * @brief Signal emitted when an error occurs.
     * @param errorString Description of the error.
     */
    void errorOccurred(const QString& errorString);
};