#include "databasemanager.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QSqlRecord>
#include <QDebug>
#include <QStringList>

#include <QFile>
#include <QDir>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>
#include <QJsonValue>

DatabaseManager::DatabaseManager()
{
}

bool DatabaseManager::connect(const QString &databasePath)
{
    if (QSqlDatabase::contains("computerClubConnection")) {
        m_database = QSqlDatabase::database(
            "computerClubConnection");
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

bool DatabaseManager::exportToJson(const QString &filePath)
{
    if (!m_database.isOpen()) {
        qDebug() << "Export error: database is not open";
        return false;
    }

    if (filePath.trimmed().isEmpty()) {
        qDebug() << "Export error: empty file path";
        return false;
    }

    QJsonObject root;

    root["exportDate"] =
        QDateTime::currentDateTime().toString(Qt::ISODate);

    const QStringList tables = {
        "users",
        "computers",
        "rates",
        "bookings",
        "sessions"
    };

    for (const QString &tableName : tables) {
        QString queryText;

        // Пароли пользователей намеренно не экспортируются.
        if (tableName == "users") {
            queryText =
                "SELECT id, name, email, role FROM users";
        } else {
            queryText = "SELECT * FROM " + tableName;
        }

        QSqlQuery query(m_database);

        if (!query.exec(queryText)) {
            qDebug() << "Export query error:"
                     << tableName
                     << query.lastError().text();
            return false;
        }

        QJsonArray rows;
        const QSqlRecord record = query.record();

        while (query.next()) {
            QJsonObject row;

            for (int i = 0; i < record.count(); ++i) {
                const QString fieldName =
                    record.fieldName(i);

                const QVariant value = query.value(i);

                if (value.isNull()) {
                    row[fieldName] = QJsonValue(
                        QJsonValue::Null);
                } else {
                    row[fieldName] =
                        QJsonValue::fromVariant(value);
                }
            }

            rows.append(row);
        }

        root[tableName] = rows;
    }

    const QJsonDocument document(root);

    QFile file(filePath);

    if (!file.open(QIODevice::WriteOnly |
                   QIODevice::Truncate)) {
        qDebug() << "JSON file open error:"
                 << file.errorString();
        return false;
    }

    const QByteArray jsonData =
        document.toJson(QJsonDocument::Indented);

    if (file.write(jsonData) != jsonData.size()) {
        qDebug() << "JSON file write error:"
                 << file.errorString();
        file.close();
        return false;
    }

    file.close();

    qDebug() << "JSON export completed:" << filePath;

    return true;
}