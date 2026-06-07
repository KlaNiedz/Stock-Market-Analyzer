#pragma once
#ifndef DATABASEQUERIES_H
#define DATABASEQUERIES_H

#include <QString>

namespace Queries {
const QString createInstrumentTable = R"(
        CREATE TABLE IF NOT EXISTS instruments(
            instrument_id INTEGER PRIMARY KEY AUTOINCREMENT,
            name TEXT NOT NULL UNIQUE,
            shortname TEXT NOT NULL UNIQUE CHECK(shortname = UPPER(shortname))
            );
    )";

const QString insertInstrument = R"(
    INSERT INTO instruments (name, shortname) VALUES (:name, :shortname);
)";

const QString getAllInstruments = R"(
        SELECT name,shortname
        FROM instruments;
    )";

const QString CreateQuoteTable = R"(
        CREATE TABLE IF NOT EXISTS quotes(
            id          INTEGER PRIMARY KEY AUTOINCREMENT,
            symbol      TEXT NOT NULL,
            current     REAL,
            change      REAL,
            pct_change  REAL,
            high        REAL,
            low         REAL,
            open        REAL,
            prev_close  REAL,
            fetched_at  DATETIME DEFAULT CURRENT_TIMESTAMP
        );
    )";

const QString InsertQuote = R"(
        INSERT OR IGNORE INTO quotes (symbol, current, change, pct_change, high, low, open, prev_close)
        VALUES (:symbol, :current, :change, :pct_change, :high, :low, :open, :prev_close);
    )";

const QString GetLatestQuote = R"(
        SELECT * FROM quotes
        WHERE symbol = :symbol
        ORDER BY fetched_at DESC
        LIMIT 1;
    )";

const QString CreateCandlestickTable = R"(
    CREATE TABLE IF NOT EXISTS candlesticks(
        id        INTEGER PRIMARY KEY AUTOINCREMENT,
        symbol    TEXT NOT NULL,
        timestamp INTEGER NOT NULL,
        resolution TEXT,
        open      REAL,
        high      REAL,
        low       REAL,
        close     REAL,
        volume    REAL,
        UNIQUE(symbol, resolution, timestamp)
    );
)";

const QString InsertCandlestick = R"(
    INSERT OR IGNORE INTO candlesticks (symbol, resolution, timestamp, open, high, low, close, volume)
    VALUES (:symbol, :resolution, :timestamp, :open, :high, :low, :close, :volume);
)";

const QString GetCandlesticks = R"(
    SELECT * FROM candlesticks
    WHERE symbol = :symbol
    AND resolution = :resolution
    AND timestamp >= :from
    AND timestamp <= :to
    ORDER BY timestamp ASC;
)";

const QString CreateCurrentPriceTable = R"(
    CREATE TABLE IF NOT EXISTS current_prices(
        id        INTEGER PRIMARY KEY AUTOINCREMENT,
        symbol    TEXT NOT NULL,
        price     REAL,
        timestamp INTEGER,
        volume    REAL
    );
)";

const QString InsertCurrentPrice = R"(
    INSERT OR IGNORE INTO current_prices (symbol, price, timestamp, volume)
    VALUES (:symbol, :price, :timestamp, :volume);
)";

const QString CreateCompanyNewsTable = R"(
    CREATE TABLE IF NOT EXISTS company_news(
        id        INTEGER PRIMARY KEY AUTOINCREMENT,
        category  TEXT,
        headline  TEXT,
        url       TEXT,
        related   TEXT,
        source    TEXT,
        summary   TEXT,
        datetime  INTEGER
    );
)";

const QString InsertCompanyNews = R"(
    INSERT OR IGNORE INTO company_news (category, headline, url, related, source, summary, datetime)
    VALUES (:category, :headline, :url, :related, :source, :summary, :datetime);
)";

}  // namespace Queries

#endif