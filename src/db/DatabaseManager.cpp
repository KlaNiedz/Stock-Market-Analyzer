#include "DatabaseManager.h"

#include <QDebug>
#include <QSqlError>
#include <QSqlQuery>
#include <optional>

#include "DatabaseQueries.h"
#include "Models.h"

DatabaseManager::DatabaseManager() {
    m_db = QSqlDatabase::addDatabase("QSQLITE");
}
DatabaseManager::~DatabaseManager() {
    closeConnection();
}
bool DatabaseManager::openConnection(const QString& dbname) {
    m_db.setDatabaseName(dbname);

    if (!m_db.open()) {  // open() - sprawdzam stan: czy uda sie polaczyc
        qDebug() << "Error with connecting to DB: " << m_db.lastError().text();
        return false;
    }
    qDebug() << "Connected to DB: " << dbname;
    return true;
}

void DatabaseManager::closeConnection() {
    if (m_db.isOpen()) {  // sprawdzam czy jestesmy polaczeni
        m_db.close();
    }
}

bool DatabaseManager::isOpen() const {
    return m_db.isOpen();
}

bool DatabaseManager::initTables() {
    if (!m_db.isOpen()) {
        qDebug() << "Cant make tables - DB is not opened";
        return false;
    }

    QSqlQuery query;
    if (!query.exec(Queries::createInstrumentTable)) {
        qDebug() << "Error while creating instrument table: :" << query.lastError().text();
        return false;
    }

    if (!query.exec(Queries::CreateQuoteTable)) {
        qDebug() << "Error while creating quotes table: :" << query.lastError().text();
        return false;
    }

    qDebug() << "Database schema is ready";
    return true;
}

bool DatabaseManager::addInstrument(const QString& name, const QString& shortname) {
    if (name.trimmed().isEmpty() || shortname.trimmed().isEmpty()) {
        qWarning() << "Cannot add instrument: Name or shortname is empty.";
        return false;
    }
    if (!m_db.isOpen()) {
        qWarning() << "Database not open. Cannot insert instrument.";
        return false;
    }

    QSqlQuery query;
    query.prepare(Queries::insertInstrument);

    query.bindValue(":name", name);
    query.bindValue(":shortname", shortname);

    if (!query.exec()) {
        qCritical() << "Insert failed:" << query.lastError().text();
        return false;
    }

    qDebug() << "Instrument added successfully:" << shortname;
    return true;
}

bool DatabaseManager::saveQuote(const Quote& quote) {
    QSqlQuery query;
    query.prepare(Queries::InsertQuote);

    query.bindValue(":symbol", quote.symbol);
    query.bindValue(":current", quote.currentPrice);
    query.bindValue(":change", quote.change);
    query.bindValue(":pct_change", quote.percentChange);
    query.bindValue(":high", quote.highPrice);
    query.bindValue(":low", quote.lowPrice);
    query.bindValue(":open", quote.openPrice);
    query.bindValue(":prev_close", quote.previousClose);

    if (!query.exec()) {
        qCritical() << "saveQuote failed:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::saveCompanyNews([[maybe_unused]] const CompanyNews& companyNews) {
    //  TO DO
    return true;
}

bool DatabaseManager::saveHistoricalData([[maybe_unused]] const HistoricalData& historicalData) {
    //  TO DO
    return true;
}

bool DatabaseManager::saveCurrentPrice([[maybe_unused]] const CurrentPrice& currentPrice) {
    // TO DO
    return true;
}