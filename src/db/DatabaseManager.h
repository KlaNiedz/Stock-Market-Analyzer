#pragma once
#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QSqlDatabase>
#include <QSqlError>
#include <QString>

#include "DatabaseManagerInterface.h"

class DatabaseManager : public DatabaseManagerInterface {
   public:
    DatabaseManager();
    ~DatabaseManager();

    bool openConnection(const QString& dbName) override;
    void closeConnection() override;
    bool isOpen() const override;
    bool initTables() override;
    bool addInstrument(const QString& name, const QString& shortcut) override;
    bool saveQuote(const Quote& quote) override;
    bool saveCompanyNews(const CompanyNews& companyNews) override;
    bool saveHistoricalData(const HistoricalData& historicalData) override;
    bool saveCurrentPrice(const CurrentPrice& currentPrice) override;
    QList<Candlestick> getCandlesticks(const QString& symbol, const QString& resolution,
                                       qint64 from, qint64 to) override;

   private:
    QSqlDatabase m_db;
};
#endif