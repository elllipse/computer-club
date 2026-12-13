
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

private:
    QSqlDatabase m_database;
};

#endif // DATABASEMANAGER_H
