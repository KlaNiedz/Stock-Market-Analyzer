#pragma once
#include <QString>

#include "Models.h"

class DatabaseManagerInterface {
   public:
    virtual ~DatabaseManagerInterface() = default;

    virtual bool saveQuote(const Quote& quote) = 0;
    virtual bool openConnection(const QString& dbName) = 0;
    virtual void closeConnection() = 0;
    virtual bool isOpen() const = 0;
    virtual bool initTables() = 0;
    virtual bool addInstrument(const QString& name, const QString& shortcut) = 0;
    virtual bool saveCompanyNews(const CompanyNews& companyNews) = 0;
    virtual bool saveHistoricalData(const HistoricalData& historicalData) = 0;
    virtual bool saveCurrentPrice(const CurrentPrice& currentPrice) = 0;
    virtual QList<Candlestick> getCandlesticks(const QString& symbol, const QString& resolution,
                                               qint64 from, qint64 to) = 0;
};
