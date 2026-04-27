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
        INSERT INTO quotes (symbol, current, change, pct_change, high, low, open, prev_close)
        VALUES (:symbol, :current, :change, :pct_change, :high, :low, :open, :prev_close);
    )";

    const QString GetLatestQuote = R"(
        SELECT * FROM quotes
        WHERE symbol = :symbol
        ORDER BY fetched_at DESC
        LIMIT 1;
    )";
}

#endif