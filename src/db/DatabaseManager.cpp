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

    if (!query.exec(Queries::CreateCandlestickTable)) {
        qDebug() << "Error while creating candlesticks table:" << query.lastError().text();
        return false;
    }

    if (!query.exec(Queries::CreateCurrentPriceTable)) {
        qDebug() << "Error while creating current_prices table:" << query.lastError().text();
        return false;
    }

    if (!query.exec(Queries::CreateCompanyNewsTable)) {
        qDebug() << "Error while creating company_news table:" << query.lastError().text();
        return false;
    }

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

bool DatabaseManager::saveHistoricalData(const HistoricalData& historicalData) {
    for (const auto& candle : historicalData.candles) {
        QSqlQuery query;
        query.prepare(Queries::InsertCandlestick);
        query.bindValue(":symbol", candle.symbol);
        query.bindValue(":timestamp", candle.timestamp);
        query.bindValue(":resolution", historicalData.interval);
        query.bindValue(":open", candle.open);
        query.bindValue(":high", candle.high);
        query.bindValue(":low", candle.low);
        query.bindValue(":close", candle.close);
        query.bindValue(":volume", candle.volume);

        if (!query.exec()) {
            qCritical() << "saveHistoricalData failed:" << query.lastError().text();
            return false;
        }
    }
    return true;
}

bool DatabaseManager::saveCurrentPrice(const CurrentPrice& currentPrice) {
    QSqlQuery query;
    query.prepare(Queries::InsertCurrentPrice);
    query.bindValue(":symbol", currentPrice.symbol);
    query.bindValue(":price", currentPrice.price);
    query.bindValue(":timestamp", currentPrice.timestamp);
    query.bindValue(":volume", currentPrice.volume);

    if (!query.exec()) {
        qCritical() << "saveCurrentPrice failed:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::saveCompanyNews(const CompanyNews& companyNews) {
    QSqlQuery query;
    query.prepare(Queries::InsertCompanyNews);
    query.bindValue(":category", companyNews.category);
    query.bindValue(":headline", companyNews.headline);
    query.bindValue(":url", companyNews.url);
    query.bindValue(":related", companyNews.related);
    query.bindValue(":source", companyNews.source);
    query.bindValue(":summary", companyNews.summary);
    query.bindValue(":datetime", companyNews.datetime);

    if (!query.exec()) {
        qCritical() << "saveCompanyNews failed:" << query.lastError().text();
        return false;
    }
    return true;
}

QList<Candlestick> DatabaseManager::getCandlesticks(const QString& symbol,
                                                    const QString& resolution, qint64 from,
                                                    qint64 to) {
    QList<Candlestick> candles;
    QSqlQuery query;
    query.prepare(Queries::GetCandlesticks);
    query.bindValue(":symbol", symbol);
    query.bindValue(":resolution", resolution);
    query.bindValue(":from", from);
    query.bindValue(":to", to);

    if (!query.exec()) {
        qCritical() << "getCandlesticks failed:" << query.lastError().text();
        return candles;
    }

    while (query.next()) {
        Candlestick c;
        c.symbol = query.value("symbol").toString();
        c.timestamp = query.value("timestamp").toLongLong();
        c.open = query.value("open").toDouble();
        c.high = query.value("high").toDouble();
        c.low = query.value("low").toDouble();
        c.close = query.value("close").toDouble();
        c.volume = query.value("volume").toDouble();
        candles.append(c);
    }
    return candles;
}