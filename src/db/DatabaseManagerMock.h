#pragma once
#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QSqlDatabase>
#include <QSqlError>
#include <QString>
#include <optional>
#include <vector>

#include "DatabaseManagerInterface.h"
using namespace std;

class DatabaseManagerMock : public DatabaseManagerInterface {
   public:
    // saved data
    std::vector<Quote> savedQuotes;
    std::vector<HistoricalData> savedHistoricalData;
    std::vector<CurrentPrice> savedCurrentPrices;
    std::vector<CompanyNews> savedCompanyNews;

    // flags for errors simulation
    bool shouldFailSave = false;
    bool shouldFailConnect = false;
    bool shouldFailInit = false;

    bool openConnection([[maybe_unused]] const QString& dbName) override {
        return !shouldFailConnect;
    };
    void closeConnection() override {};

    bool isOpen() const override {
        return !shouldFailConnect;
    };
    bool initTables() override {
        return !shouldFailInit;
    };
    bool addInstrument([[maybe_unused]] const QString& name,
                       [[maybe_unused]] const QString& shortcut) override {
        return true;
    };
    bool saveQuote(const Quote& quote) override {
        if (shouldFailSave) return false;
        savedQuotes.push_back(quote);
        return true;
    };

    template <typename DataType>
    int countSaved(const QString& symbol, const std::vector<DataType>& data) {
        int count = 0;
        for (const auto& q : data) {
            if constexpr (std::is_same_v<DataType, CompanyNews>) {
                if (q.related == symbol) count++;
            } else if (q.symbol == symbol)
                count++;
        }
        return count;
    }

    template <typename DataType>
    std::optional<DataType> lastSavedData(const QString& symbol,
                                          const std::vector<DataType>& data) {
        for (auto q = data.rbegin(); q != data.rend(); ++q) {
            if constexpr (std::is_same_v<DataType, CompanyNews>) {
                if (q->related == symbol) return *q;
            } else if (q->symbol == symbol)
                return *q;
        }
        return std::nullopt;
    }

    bool isEmpty() const {
        return savedQuotes.empty() && savedHistoricalData.empty() && savedCurrentPrices.empty() &&
               savedCompanyNews.empty();
    }

    bool saveHistoricalData(const HistoricalData& historicalData) override {
        if (shouldFailSave) return false;
        savedHistoricalData.push_back(historicalData);
        return true;
    }

    bool saveCurrentPrice(const CurrentPrice& currentPrice) override {
        if (shouldFailSave) return false;
        savedCurrentPrices.push_back(currentPrice);
        return true;
    }

    bool saveCompanyNews(const CompanyNews& companyNews) override {
        if (shouldFailSave) return false;
        savedCompanyNews.push_back(companyNews);
        return true;
    }

    QList<Candlestick> getCandlesticks(const QString& symbol, const QString& resolution,
                                       qint64 from, qint64 to) override {
        QList<Candlestick> result;
        for (const auto& hd : savedHistoricalData) {
            if (hd.interval != resolution) continue;
            for (const auto& c : hd.candles) {
                if (c.symbol == symbol && c.timestamp >= from && c.timestamp <= to)
                    result.append(c);
            }
        }
        return result;
    }

    /**
     * @brief Simulates an error.
     */
    void simulateErrorSave() {
        shouldFailSave = true;
    };

   private:
    QSqlDatabase m_db;
};
#endif