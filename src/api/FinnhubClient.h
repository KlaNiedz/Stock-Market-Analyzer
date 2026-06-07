#pragma once
#include <QNetworkAccessManager>

#include "FinnhubClientInterface.h"

/**
 * @class FinnhubClient
 * @brief Implementation of Finnhub REST API client.
 *
 * Provides methods to fetch stock quotes and company news from
 * the Finnhub API and emit signals when data is received.
 */
class FinnhubClient : public FinnhubClientInterface {
    Q_OBJECT

   public:
    /**
     * @brief Constructs a FinnhubClient with an API key.
     * @param apiKey The Finnhub API key for authentication.
     * @param parent Pointer to the parent QObject.
     */
    explicit FinnhubClient(const QString& apiKey, QObject* parent = nullptr);

    /**
     * @brief Fetches current quote for a stock symbol.
     * @param symbol The stock ticker symbol (e.g., "AAPL").
     */
    void fetchQuote(const QString& symbol) override;

    /**
     * @brief Fetches latest company news for a stock symbol.
     * @param symbol The stock ticker symbol (e.g., "AAPL").
     */
    void fetchCompanyNews(const QString& symbol) override;

   private:
    /**
     * @brief Type alias for callback function handling responses.
     */
    using Callback = std::function<void(const QJsonDocument&)>;

    /**
     * @brief Sends an HTTP request to the Finnhub API.
     * @param endpoint The API endpoint path.
     * @param params URL query parameters.
     * @param onSuccess Callback function to invoke on successful response.
     */
    void sendRequest(const QString& endpoint, const QUrlQuery& params, Callback onSuccess);

    /**
     * @brief Builds a properly formatted HTTP request for the API.
     * @param endpoint The API endpoint path.
     * @param params URL query parameters.
     * @return QNetworkRequest ready to send.
     */
    QNetworkRequest buildRequest(const QString& endpoint, const QUrlQuery& params);

    QNetworkAccessManager* manager;  ///< Network access manager for HTTP requests
    QString apiKey;                  ///< Finnhub API authentication key
    const QString ROOT_URL = "https://finnhub.io/api/v1";  ///< Finnhub API base URL
};
