#pragma once
#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include "DatabaseManagerInterface.h"

#include <QSqlDatabase>
#include <QSqlError>
#include <QString>

class DatabaseManagerMock : public DatabaseManagerInterface {
    public:
        // saved data
        std::vector<Quote> savedQuotes;
    
        // flags for errors simulation
        bool shouldFailSave    = false;
        bool shouldFailConnect = false;
        bool shouldFailInit    = false;


        bool openConnection(const QString& dbName) override {
            return !shouldFailConnect;
        };
        void closeConnection() override {};

        bool isOpen() const override {
            return !shouldFailConnect;
        };
        bool initTables() override {
            return !shouldFailInit;
        };
        bool addInstrument(const QString& name, const QString& shortcut) override {
            return true;
        };
        bool saveQuote(const Quote& quote) override {
            if (shouldFailSave) return false;
            savedQuotes.push_back(quote);
            return true;
        };

        int countSaved(const QString& symbol){
            int count = 0;
            for (const auto& q : savedQuotes){
                if (q.symbol == symbol) count++;
            }
            return count;
        }

        std::optional<Quote> lastSavedQuote(const QString& symbol){
            for (auto q = savedQuotes.rbegin(); q != savedQuotes.rend(); ++q){
                if (q->symbol == symbol) return *q;
            }
            return std::nullopt;
        }

        bool isEmpty() const{
            return savedQuotes.empty();
        }

    private:
        QSqlDatabase m_db;
};
#endif