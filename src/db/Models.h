#pragma once
#ifndef MODELS_H
#define MODELS_H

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

struct HistoricalData {
    // TO DO

    static HistoricalData fromJson([[maybe_unused]] const QString& symbol,
                                   [[maybe_unused]] const QJsonObject& obj) {
        HistoricalData h;
        // TO DO
        return h;
    }
};

struct CurrentPrice {
    static CurrentPrice fromJson([[maybe_unused]] const QString& symbol,
                                 [[maybe_unused]] double price,
                                 [[maybe_unused]] long long timestamp) {
        CurrentPrice cp;
        // TO DO
        return cp;
    }
};

#endif