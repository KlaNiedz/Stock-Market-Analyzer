#include "DatabaseManager.h"
#include <QDebug>

DatabaseManager::DatabaseManager(){
    m_db = QSqlDatabase::addDatabase("QSQLITE");
}
DatabaseManager::~DatabaseManager(){
    closeConnection();
}
bool DatabaseManager::openConnection(const QString& dbname){
    m_db.setDatabaseName(dbname);

    if(!m_db.open()){ // open() - sprawdzam stan: czy uda sie polaczyc
        qDebug() << "Error with connecting to DB: "<< m_db.lastError().text();
        return false;
    }
    qDebug() << "Connected to DB: "<< dbname;
    return true;
}

void DatabaseManager::closeConnection(){
    if(m_db.isOpen()){ // sprawdzam czy jestesmy polaczeni
        m_db.close();
    }
}

bool DatabaseManager::isOpen() const{
    return m_db.isOpen();
}