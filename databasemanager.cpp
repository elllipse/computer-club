
#include "databasemanager.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QStringList>

DatabaseManager::DatabaseManager()
{
}

bool DatabaseManager::connect(const QString &databasePath)
{
    if (QSqlDatabase::contains("computerClubConnection")) {
        m_database = QSqlDatabase::database("computerClubConnection");
    } else {
        m_database = QSqlDatabase::addDatabase(
            "QSQLITE", "computerClubConnection");
    }

    m_database.setDatabaseName(databasePath);

    if (!m_database.open()) {
        qDebug() << "Database connection error:"
                 << m_database.lastError().text();
        return false;
    }

    return true;
}

bool DatabaseManager::createTables()
{
    if (!m_database.isOpen())
        return false;

    const QStringList queries = {
        "CREATE TABLE IF NOT EXISTS users ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "name TEXT NOT NULL,"
        "email TEXT NOT NULL UNIQUE,"
        "password TEXT NOT NULL,"
        "role INTEGER NOT NULL)",

        "CREATE TABLE IF NOT EXISTS computers ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "name TEXT NOT NULL,"
        "specifications TEXT,"
        "status INTEGER NOT NULL)",

        "CREATE TABLE IF NOT EXISTS rates ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "name TEXT NOT NULL,"
        "hourly_price REAL NOT NULL,"
        "description TEXT)",

        "CREATE TABLE IF NOT EXISTS bookings ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "user_id INTEGER NOT NULL,"
        "computer_id INTEGER NOT NULL,"
        "rate_id INTEGER NOT NULL,"
        "start_time TEXT NOT NULL,"
        "duration REAL NOT NULL,"
        "status INTEGER NOT NULL)",

        "CREATE TABLE IF NOT EXISTS sessions ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "user_id INTEGER NOT NULL,"
        "computer_id INTEGER NOT NULL,"
        "rate_id INTEGER NOT NULL,"
        "start_time TEXT NOT NULL,"
        "end_time TEXT,"
        "cost REAL NOT NULL,"
        "active INTEGER NOT NULL)"
    };

    for (const QString &queryText : queries) {
        QSqlQuery query(m_database);

        if (!query.exec(queryText)) {
            qDebug() << "Table creation error:"
                     << query.lastError().text();
            return false;
        }
    }

    // Проверяем наличие столбца duration в таблице bookings
    QSqlQuery checkQuery(m_database);

    if (!checkQuery.exec("PRAGMA table_info(bookings)")) {
        qDebug() << "Table structure check error:"
                 << checkQuery.lastError().text();
        return false;
    }

    bool hasDuration = false;

    while (checkQuery.next()) {
        if (checkQuery.value("name").toString() == "duration") {
            hasDuration = true;
            break;
        }
    }

    if (!hasDuration) {
        qDebug() << "В таблице bookings отсутствует столбец duration";
        return false;
    }

    return true;
}

bool DatabaseManager::executeQuery(const QString &queryText)
{
    if (!m_database.isOpen())
        return false;

    QSqlQuery query(m_database);

    if (!query.exec(queryText)) {
        qDebug() << "SQL query error:"
                 << query.lastError().text();
        return false;
    }

    return true;
}

QSqlDatabase DatabaseManager::getDatabase() const
{
    return m_database;
}
