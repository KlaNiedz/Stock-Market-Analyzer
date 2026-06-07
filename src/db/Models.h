#pragma once
#ifndef MODELS_H
#define MODELS_H

#include <QJsonArray>
#include <QJsonObject>
#include <QString>

/**
 * @struct Quote
 * @brief Represents a stock quote with current price and trading information.
 *
 * This struct contains real-time or near real-time stock quote data including
 * current price, price changes, high/low prices, and opening price.
 */
struct Quote {
    double currentPrice;   ///< Current price (c)
    double change;         ///< Price change (d)
    double percentChange;  ///< Percent change (dp)
    double highPrice;      ///< High price for the period (h)
    double lowPrice;       ///< Low price for the period (l)
    double openPrice;      ///< Opening price (o)
    double previousClose;  ///< Previous close price (pc)
    int fetched_at;        ///< Timestamp when data was fetched (t)
    QString symbol;        ///< Stock symbol (e.g. "AAPL")

    /**
     * @brief Constructs a Quote object from JSON data.
     * @param symbol The stock symbol.
     * @param obj The JSON object containing quote data.
     * @return Quote object populated with JSON data.
     */
    static Quote fromJson(const QString& symbol, const QJsonObject& obj) {
        Quote q;
        q.symbol = symbol;
        q.currentPrice = obj["c"].toDouble();
        q.change = obj["d"].toDouble();
        q.percentChange = obj["dp"].toDouble();
        q.highPrice = obj["h"].toDouble();
        q.lowPrice = obj["l"].toDouble();
        q.openPrice = obj["o"].toDouble();
        q.previousClose = obj["pc"].toDouble();
        return q;
    }
};

/**
 * @struct CompanyNews
 * @brief Represents a news article related to a company or stock.
 *
 * Contains information about news articles including headline, source,
 * summary, and relevant dates.
 */
struct CompanyNews {
    QString category;    ///< News category
    QString headline;    ///< Headline of the news article
    QString url;         ///< URL to the full article
    QString related;     ///< Related stocks or companies
    QString source;      ///< Source of the news
    QString summary;     ///< Summary of the news article
    long long datetime;  ///< Unix timestamp of the news publication

    /**
     * @brief Constructs a CompanyNews object from JSON data.
     * @param obj The JSON object containing company news data.
     * @return CompanyNews object populated with JSON data.
     */
    static CompanyNews fromJson(const QJsonObject& obj) {
        CompanyNews n;
        n.category = obj["category"].toString();
        n.headline = obj["headline"].toString();
        n.url = obj["url"].toString();
        n.related = obj["related"].toString();
        n.source = obj["source"].toString();
        n.summary = obj["summary"].toString();
        n.datetime = obj["datetime"].toInteger();
        return n;
    }
};

/**
 * @struct Candlestick
 * @brief Represents a candlestick data point for charting.
 *
 * Contains OHLCV (Open, High, Low, Close, Volume) data for a specific
 * time period used in technical analysis and charting.
 */
struct Candlestick {
    QString symbol;    ///< Stock symbol
    qint64 timestamp;  ///< Timestamp of the candle (in milliseconds)
    double open;       ///< Opening price
    double high;       ///< Highest price during period
    double low;        ///< Lowest price during period
    double close;      ///< Closing price
    double volume;     ///< Trading volume
};

class HistoricalData {
   public:
    QString symbol;
    QList<Candlestick> candles;
    QString interval;

    /**
     * @brief Parses historical data from Yahoo Finance JSON format.
     *
     * Extracts OHLCV data from Yahoo Finance API response and creates
     * candlestick objects. Converts timestamps from seconds to milliseconds.
     *
     * @param symbol The stock symbol.
     * @param json The JSON object from Yahoo Finance API.
     * @return HistoricalData object populated with candlesticks.
     */
    static HistoricalData fromJson(const QString& symbol, const QJsonObject& json) {
        HistoricalData historicalData;
        historicalData.symbol = symbol;

        QJsonObject chart = json["chart"].toObject();
        QJsonArray result = chart["result"].toArray();
        if (result.isEmpty()) return historicalData;

        QJsonObject firstResult = result[0].toObject();
        QJsonArray timestamps = firstResult["timestamp"].toArray();

        QJsonObject indicators = firstResult["indicators"].toObject();
        QJsonArray quoteArray = indicators["quote"].toArray();
        if (quoteArray.isEmpty()) return historicalData;

        QJsonObject quote = quoteArray[0].toObject();

        QJsonArray opens = quote["open"].toArray();
        QJsonArray highs = quote["high"].toArray();
        QJsonArray lows = quote["low"].toArray();
        QJsonArray closes = quote["close"].toArray();
        QJsonArray volumes = quote["volume"].toArray();

        for (int i = 0; i < timestamps.size(); ++i) {
            if (closes[i].isNull() || opens[i].isNull()) continue;

            Candlestick candle;
            candle.symbol = symbol;
            candle.timestamp = timestamps[i].toVariant().toLongLong() *
                               1000;  // Yahoo daje sekundy, mnożymy x1000 dla milisekund
            candle.open = opens[i].toDouble();
            candle.high = highs[i].toDouble();
            candle.low = lows[i].toDouble();
            candle.close = closes[i].toDouble();
            candle.volume = volumes[i].toDouble();

            // Dodajemy kompletną świeczkę do naszej paczki
            historicalData.candles.append(candle);
        }

        return historicalData;
    }
};

/**
 * @struct CurrentPrice
 * @brief Represents the current price data for a stock.
 *
 * Contains current price information with timestamp and volume data.
 */
struct CurrentPrice {
    QString symbol;
    double price;
    long long timestamp;
    double volume;
    /**
     * @brief Constructs a CurrentPrice object from price data.
     *
     * Creates a CurrentPrice object from individual price components.
     *
     * @param symbol The stock symbol.
     * @param price The current price value.
     * @param timestamp The timestamp of the price update (in milliseconds).
     * @param volume The trading volume.
     * @return CurrentPrice object.
     */
    static CurrentPrice fromJson(const QString& symbol, double price, long long timestamp,
                                 double volume) {
        CurrentPrice cp;
        cp.symbol = symbol;
        cp.price = price;
        cp.timestamp = timestamp;
        cp.volume = volume;
        return cp;
    }
};

#endif