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
}

#endif