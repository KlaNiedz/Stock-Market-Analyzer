#include "DataService.h"

#include <QJsonArray>

DataService::DataService(DatabaseManagerInterface* db, FinnhubClientInterface* finnhub_cl,
                         YahooFinanceClientInterface* yahoo_finance_cl,
                         FinnhubWebSocketClientInterface* finnhub_websocket_cl, QObject* parent)
    : QObject(parent),
      db_manager(db),
      finnhub_client(finnhub_cl),
      yahoo_finance_client(yahoo_finance_cl),
      finnhub_websocket_client(finnhub_websocket_cl),
      currentInterval("1d"),
      currentCandleTimestamp(0) {
    connect(finnhub_client, &FinnhubClientInterface::quoteReceived, this,
            &DataService::onQuoteReceived);
    connect(finnhub_client, &FinnhubClientInterface::comapanyNewsReceived, this,
            &DataService::onComapnyNewsReceived);
    connect(yahoo_finance_client, &YahooFinanceClientInterface::historicalDataReceived, this,
            &DataService::onHistoricalDataReceived);
    connect(finnhub_websocket_client, &FinnhubWebSocketClientInterface::messageReceived, this,
            &DataService::onMessageReceived);

    connect(finnhub_client, &FinnhubClientInterface::error, this, &DataService::fetchError);

    finnhub_websocket_client->connectToServer();
}

void DataService::fetchAndSaveQuote(const QString& symbol) {
    finnhub_client->fetchQuote(symbol);
}

void DataService::onQuoteReceived(const QString& symbol, const QJsonObject& json) {
    qDebug() << "onQuoteReceived";
    Quote quote = Quote::fromJson(symbol, json);

    if (!db_manager->saveQuote(quote)) {
        qWarning() << "Failed to save quote for: " << symbol;
        emit fetchError("Failed to save quote for: " + symbol);
        return;
    }
    emit quoteReady(quote);
}

void DataService::onError(const QString& error) {
    qWarning() << "DataService error:" << error;
    emit fetchError(error);
}

void DataService::fetchAndSaveCompanyNews(const QString& symbol) {
    finnhub_client->fetchCompanyNews(symbol);
}

void DataService::onComapnyNewsReceived(const QString& symbol, const QJsonArray& json) {
    qDebug() << "onNewsReceived";
    int count = std::min(10, static_cast<int>(json.size()));
    for (int i = 0; i < count; ++i) {
        CompanyNews companyNews = CompanyNews::fromJson(json[i].toObject());
        if (!db_manager->saveCompanyNews(companyNews)) {
            qWarning() << "Failed to save stock news for: " << symbol;
            emit fetchError("Failed to save stock news for: " + symbol);
            return;
        }
        emit companyNewsReady(companyNews);
    }
}

void DataService::fetchAndSaveHistoricalData(const QString& ticker, const QDateTime& start,
                                             const QDateTime& end, const QString& interval) {
    currentInterval = interval;
    yahoo_finance_client->fetchHistoricalData(ticker, start, end, interval);
}

void DataService::onHistoricalDataReceived(const QString& symbol, const QJsonObject& json) {
    qDebug() << "onHistoricalDataReceived";
    HistoricalData hdata = HistoricalData::fromJson(symbol, json);

    if (!db_manager->saveHistoricalData(hdata)) {
        qWarning() << "Failed to save historical data for: " << symbol;
        emit fetchError("Failed to save historical data for: " + symbol);
        return;
    }

    allClosePrices.clear();
    allClosePrices.reserve(hdata.candles.size());

    for (const auto& candle : hdata.candles) {
        allClosePrices.append(candle.close);
    }
    if (!hdata.candles.isEmpty()) {
        currentLiveCandle = hdata.candles.last();
        currentIntervalVolume = currentLiveCandle.volume;
        currentCandleTimestamp = currentLiveCandle.timestamp;
    }

    emit historicalDataReady(hdata);
}

void DataService::onMessageReceived(const QString& symbol, double price, long long timestamp,
                                    double volume) {
    qDebug() << "onMessageReceived";
    CurrentPrice current_price = CurrentPrice::fromJson(symbol, price, timestamp, volume);

    if (!db_manager->saveCurrentPrice(current_price)) {
        qWarning() << "Failed to save current price for: " << symbol;
        emit fetchError("Failed to save current price for: " + symbol);
        return;
    }
    long long intervalMs;
    if (currentInterval == "1d")
        intervalMs = 24 * 60 * 60000;
    else if (currentInterval == "1wk")
        intervalMs = 7 * 24 * 60 * 60000;

    long long start_interval = (timestamp / intervalMs) * intervalMs;

    if (start_interval == currentCandleTimestamp || currentCandleTimestamp == 0) {
        currentIntervalVolume += volume;
        currentLiveCandle.close = price;
        if (price > currentLiveCandle.high) currentLiveCandle.high = price;
        if (price < currentLiveCandle.low) currentLiveCandle.low = price;
        if (!allClosePrices.isEmpty()) {
            allClosePrices.last() = price;
        } else {
            allClosePrices.append(price);
        }
    } else {
        currentCandleTimestamp = start_interval;

        allClosePrices.append(price);
        currentLiveCandle.open = price;
        currentLiveCandle.close = price;
        currentLiveCandle.low = price;
        currentLiveCandle.high = price;
        currentIntervalVolume = volume;
    }

    emit currentPriceReady(current_price);
}

/**
 * \brief Subscribes to the live data stream for the given stock symbol.
 *
 * This method manages the active WebSocket stream. If the application is
 * currently subscribing to a different symbol, it will automatically
 * unsubscribe from it before activating the new stream to prevent data overlap
 * on the chart.
 *
 * \param symbol The stock ticker symbol to stream (e.g., "AAPL", "TSLA").
 */
void DataService::fetchAndSaveCurrentPrice(const QString& symbol) {
    if (!currentActiveSymbol.isEmpty() && currentActiveSymbol != symbol) {
        finnhub_websocket_client->unsubscribeSymbol(currentActiveSymbol);
    }

    currentActiveSymbol = symbol;

    finnhub_websocket_client->subscribeSymbol(symbol);
}

/**
 * \brief Stops the currently active live data stream.
 *
 * This method sends an unsubscribe request to the WebSocket client for the
 * currently tracked instrument and clears the internal active symbol tracker.
 * It should be called when closing the chart window or exiting the application.
 */
void DataService::stopLiveStreaming() {
    if (!currentActiveSymbol.isEmpty()) {
        finnhub_websocket_client->unsubscribeSymbol(currentActiveSymbol);
        currentActiveSymbol.clear();
    }
}

/**
 * \brief Coordinates loading historical data and starting the live stream for a
 * symbol.
 *
 * This is a high-level facade method. When a user selects a stock and a
 * timeframe in the UI, this method ensures that the chart first populates with
 * past historical candles based on the specified date range and interval, and
 * then seamlessly hooks up the live WebSocket stream for real-time updates.
 *
 * \param symbol The stock ticker symbol to load and track (e.g., "AAPL").
 * \param start The start date and time for the historical data range.
 * \param end The end date and time for the historical data range.
 * \param interval The data resolution interval (e.g., "1d", "1m", "5m").
 * Defaults to "1d".
 */
void DataService::setActiveTrackedSymbol(const QString& symbol, const QDateTime& start,
                                         const QDateTime& end, const QString& interval) {
    if (symbol.isEmpty()) return;

    qDebug() << "DataService: Switching active tracked symbol to:" << symbol
             << "Range:" << start.toString(Qt::ISODate) << "to" << end.toString(Qt::ISODate)
             << "Interval:" << interval;

    fetchAndSaveHistoricalData(symbol, start, end, interval);
    fetchAndSaveCurrentPrice(symbol);
}
