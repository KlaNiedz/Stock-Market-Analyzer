#pragma once
#include <QNetworkAccessManager>

/**
 * @class YahooFinanceClientInterface
 * @brief Abstract interface for Yahoo Finance API client operations.
 *
 * Defines the contract for fetching historical candlestick data
 * from the Yahoo Finance API.
 */
class YahooFinanceClientInterface : public QObject {
    Q_OBJECT

   public:
    /**
     * @brief Constructs a YahooFinanceClientInterface.
     * @param parent Optional pointer to the parent QObject.
     */
    explicit YahooFinanceClientInterface(QObject* parent = nullptr) : QObject(parent){};

    /**
     * @brief Virtual destructor for proper cleanup of derived classes.
     */
    virtual ~YahooFinanceClientInterface() = default;

    /**
     * @brief Fetches historical candlestick data for a stock.
     *
     * Initiates an asynchronous request to fetch historical OHLCV data.
     * Results are emitted via the historicalDataReceived signal.
     *
     * @param ticker The stock ticker symbol (e.g., "AAPL").
     * @param start Start date and time for the historical range.
     * @param end End date and time for the historical range.
     * @param interval Data resolution interval (e.g., "1d", "5d", "1mo", "3mo").
     * Defaults to "1d".
     */
    virtual void fetchHistoricalData(const QString& ticker, const QDateTime& start,
                                     const QDateTime& end, const QString& interval = "1d") = 0;

   signals:
    /**
     * @brief Signal emitted when historical data is received.
     * @param symbol The stock symbol.
     * @param data The JSON object containing historical candlestick data.
     */
    void historicalDataReceived(const QString& symbol, const QJsonObject& data);

    /**
     * @brief Signal emitted when an error occurs.
     * @param errorString Description of the error.
     */
    void error(const QString& errorString);
};
