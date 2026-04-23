#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QSqlDatabase>
#include <QSqlError>
#include <QString>

class DatabaseManager {
    public:
    DatabaseManager();
    ~DatabaseManager();

    bool openConnection(const QString& dbName);
    void closeConnection();
    bool isOpen() const;

    private:
    QSqlDatabase m_db;
};
#endif