#pragma once
#ifndef MODELS_H
#define MODELS_H

#include <QJsonArray>
#include <QJsonObject>
#include <QString>

struct Quote {
    double currentPrice;   // c
    double change;         // d
    double percentChange;  // dp
    double highPrice;      // h
    double lowPrice;       // l
    double openPrice;      // o
    double previousClose;  // pc
    int fetched_at;        // t
    QString symbol;        // e.g. "AAPL"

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

struct CompanyNews {
    QString category;
    QString headline;
    QString url;
    QString related;
    QString source;
    QString summary;
    long long datetime;  // unix timestamp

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

struct Candlestick {
    QString symbol;
    qint64 timestamp;
    double open;
    double high;
    double low;
    double close;
    double volume;
};

class HistoricalData {
   public:
    QString symbol;
    QList<Candlestick> candles;

    // Funkcja parsująca z Yahoo Finance (rozbija kolumny na wiersze-obiekty)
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

struct CurrentPrice {
    static CurrentPrice fromJson([[maybe_unused]] const QString& symbol,
                                 [[maybe_unused]] double price,
                                 [[maybe_unused]] long long timestamp,
                                 [[maybe_unused]] double volume) {
        CurrentPrice cp;
        // TO DO
        return cp;
    }
};

#endif