#pragma once
// DataService.h
#include "IndicatorsCalculator.h"
#include "api/FinnhubClientInterface.h"
#include "api/FinnhubWebSocketClientInterface.h"
#include "api/YahooFinanceClientInterface.h"
#include "db/DatabaseManagerInterface.h"
#include "db/Models.h"

/**
 * @class DataService
 * @brief Handles data orchestration between financial APIs and the local
 * database.
 * * This class coordinates the fetching of quotes, company news, historical
 * data, and live streaming updates, ensuring data is persisted and signals are
 * emitted for UI updates.
 */
class DataService : public QObject {
    Q_OBJECT
   public:
    /**
     * @brief Constructs the DataService with required service interfaces.
     * @param db Pointer to the database manager instance for data persistence.
     * @param finnhub_cl Pointer to the Finnhub REST client instance.
     * @param yahoo_finance_cl Pointer to the Yahoo Finance REST client instance.
     * @param finnhub_websocket_cl Pointer to the Finnhub WebSocket client
     * instance.
     * @param parent Optional pointer to the parent QObject.
     */
    DataService(DatabaseManagerInterface* db, FinnhubClientInterface* finnhub_cl,
                YahooFinanceClientInterface* yahoo_finance_cl,
                FinnhubWebSocketClientInterface* finnhub_websocket_cl, QObject* parent = nullptr);

    /** * @brief Fetches current quote for the symbol and saves it to the
     * database.
     * @param symbol The stock ticker symbol (e.g., "AAPL").
     */
    void fetchAndSaveQuote(const QString& symbol);

    /** * @brief Fetches latest company news for the symbol and saves it.
     * @param symbol The stock ticker symbol (e.g., "AAPL").
     */
    void fetchAndSaveCompanyNews(const QString& symbol);

    /** * @brief Fetches historical candlestick data for a specific range and
     * interval.
     * @param ticker The stock ticker symbol (e.g., "AAPL").
     * @param start Start date-time for the historical range.
     * @param end End date-time for the historical range.
     * @param interval Data resolution interval (e.g., "1d", "1mo"). Defaults to
     * "1d".
     */
    void fetchAndSaveHistoricalData(const QString& ticker, const QDateTime& start,
                                    const QDateTime& end, const QString& interval = "1d");

    /** * @brief Subscribes to the live data stream for the given stock symbol.
     * * Automatically unsubscribes from any previously active symbol to prevent
     * real-time data overlap.
     * * @param symbol The stock ticker symbol to stream (e.g., "AAPL").
     */
    void fetchAndSaveCurrentPrice(const QString& symbol);

    /** * @brief Stops the currently active live data stream.
     * Unsubscribes from the active symbol and resets internal tracking.
     */
    void stopLiveStreaming();

    /** * @brief Coordinates loading historical data and starting the live stream
     * for a symbol.
     * * This serves as a high-level facade method for the UI. It ensures
     * historical candles are loaded first before seamlessly connecting the live
     * WebSocket stream.
     * * @param symbol The stock ticker symbol to load and track.
     * @param start The start date and time for the historical data range.
     * @param end The end date and time for the historical data range.
     * @param interval The data resolution interval (e.g., "1d", "1wk"). Defaults
     * to "1d".
     */
    void setActiveTrackedSymbol(const QString& symbol, const QDateTime& start, const QDateTime& end,
                                const QString& interval = "1d");

   signals:
    /**
     * @brief Signal emitted when a quote is ready.
     * @param quote The fetched quote object.
     */
    void quoteReady(const Quote& quote);

    /**
     * @brief Signal emitted when company news is ready.
     * @param companyNews The fetched company news object.
     */
    void companyNewsReady(const CompanyNews& companyNews);

    /**
     * @brief Signal emitted when historical data is ready.
     * @param historicalData The fetched historical data object.
     */
    void historicalDataReady(const HistoricalData& historicalData);

    /**
     * @brief Signal emitted when current price is ready.
     * @param currentPrice The current price object.
     */
    void currentPriceReady(const CurrentPrice& currentPrice);

    /**
     * @brief Signal emitted when a fetch error occurs.
     * @param error Error message describing what went wrong.
     */
    void fetchError(const QString& error);

   private:
    /**
     * @brief Handles received quote data and saves to database.
     * @param symbol The stock symbol.
     * @param json The JSON quote data.
     */
    void onQuoteReceived(const QString& symbol, const QJsonObject& json);

    /**
     * @brief Handles received company news and saves to database.
     * @param symbol The stock symbol.
     * @param json The JSON news array.
     */
    void onComapnyNewsReceived(const QString& symbol, const QJsonArray& json);
    /**
     * @brief Handles converting name of the symbol in order to connect with finnhub
     * @param symbol The stock symbol.
     */
    QString getFinnhubSymbol(const QString& symbol);

    /**
     * @brief Handles received historical data and saves to database.
     * @param symbol The stock symbol.
     * @param json The JSON historical data.
     */
    void onHistoricalDataReceived(const QString& symbol, const QJsonObject& json);

    /**
     * @brief Handles real-time price messages from WebSocket.
     * @param symbol The stock symbol.
     * @param price The current price.
     * @param timestamp The timestamp of the update.
     * @param volume The trading volume.
     */
    void onMessageReceived(const QString& symbol, double price, long long timestamp, double volume);

    /**
     * @brief Handles errors from API clients.
     * @param error Error message.
     */
    void onError(const QString& error);

    DatabaseManagerInterface* db_manager;                       ///< Database manager instance
    FinnhubClientInterface* finnhub_client;                     ///< Finnhub REST client
    YahooFinanceClientInterface* yahoo_finance_client;          ///< Yahoo Finance REST client
    FinnhubWebSocketClientInterface* finnhub_websocket_client;  ///< Finnhub WebSocket client
    IndicatorsCalculator* indicators_calc;                      ///< Technical indicators calculator

    QString currentActiveSymbol;       ///< Currently tracked symbol
    Candlestick currentLiveCandle;     ///< Current candle being built from live data
    QString currentInterval;           ///< Current interval for live candles
    double currentIntervalVolume;      ///< Accumulated volume for current interval
    long long currentCandleTimestamp;  ///< Timestamp of current candle
    QList<double> allClosePrices;      ///< All close prices for indicators calculation
};