#pragma once
#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include "DatabaseManagerInterface.h"

#include <QSqlDatabase>
#include <QSqlError>
#include <QString>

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

    private:
    QSqlDatabase m_db;
};
#endif