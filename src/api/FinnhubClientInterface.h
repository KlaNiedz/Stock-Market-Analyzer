#pragma once
#include <QNetworkAccessManager>

/**
 * @class FinnhubClientInterface
 * @brief Abstract interface for Finnhub REST API client operations.
 *
 * Defines the methods for fetching quote data and company news from
 * the Finnhub financial data API.
 */
class FinnhubClientInterface : public QObject {
    Q_OBJECT

   public:
    /**
     * @brief Constructs a FinnhubClientInterface.
     * @param parent Optional pointer to the parent QObject.
     */
    explicit FinnhubClientInterface(QObject* parent = nullptr) : QObject(parent){};

    /**
     * @brief Virtual destructor.
     */
    virtual ~FinnhubClientInterface() = default;

    /**
     * @brief Fetches current quote for a stock symbol.
     *
     * Initiates an asynchronous request to fetch the current quote.
     * Results are emitted via the quoteReceived signal.
     *
     * @param symbol The stock ticker symbol (e.g., "AAPL").
     */
    virtual void fetchQuote(const QString& symbol) = 0;

    /**
     * @brief Fetches latest company news for a stock symbol.
     *
     * Initiates an asynchronous request to fetch recent news articles.
     * Results are emitted via the comapanyNewsReceived signal.
     *
     * @param symbol The stock ticker symbol (e.g., "AAPL").
     */
    virtual void fetchCompanyNews(const QString& symbol) = 0;

   signals:
    /**
     * @brief Signal emitted when quote data is received.
     * @param symbol The stock symbol.
     * @param data The JSON object containing quote data.
     */
    void quoteReceived(const QString& symbol, const QJsonObject& data);

    /**
     * @brief Signal emitted when company news is received.
     * @param symbol The stock symbol.
     * @param data The JSON array containing news articles.
     */
    void comapanyNewsReceived(const QString& symbol, const QJsonArray& data);

    /**
     * @brief Signal emitted when an error occurs.
     * @param errorString Description of the error.
     */
    void error(const QString& errorString);
};
