#ifndef DATABASEQUERIES_H
#define DATABASEQUERIES_H

#include <QString>

namespace Queries {
    const QString CreateInstrumentTable = R"(
        CREATE TABLE IF NOT EXISTS instruments(
            instrument_id INTEGER PRIMARY KEY AUTOINCREMENT,
            name TEXT NOT NULL,
            shortname TEXT NOT NULL
            );
    )";
    const QString InsertInstrument = R"(
        INSERT INTO instruments (name, shortname) VALUES (:name, :shortcut);
    )";

    const QString GetInstruments = R"(
        SELECT name,shortname
        FROM instruments;
    )";
}

#endif