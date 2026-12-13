#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QSqlDatabase>
#include <QString>

class DatabaseManager
{
public:
    DatabaseManager();

    bool connect(const QString &databasePath);
    bool createTables();
    bool executeQuery(const QString &query);

    QSqlDatabase getDatabase() const;

    // Экспорт данных базы в JSON
    bool exportToJson(const QString &filePath);

private:
    QSqlDatabase m_database;
};

#endif // DATABASEMANAGER_H