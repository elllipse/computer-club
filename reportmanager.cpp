#include "reportmanager.h"
#include "databasemanager.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>

ReportManager::ReportManager(DatabaseManager *databaseManager)
    : m_databaseManager(databaseManager)
{
}

double ReportManager::getTotalRevenue(
    const QDateTime &from,
    const QDateTime &to) const
{
    if (!m_databaseManager)
        return 0.0;

    QSqlQuery query(m_databaseManager->getDatabase());

    query.prepare(
        "SELECT COALESCE(SUM(cost), 0) "
        "FROM sessions "
        "WHERE start_time >= :from AND start_time <= :to"
        );

    query.bindValue(":from", from.toString(Qt::ISODateWithMs));
    query.bindValue(":to", to.toString(Qt::ISODateWithMs));

    if (!query.exec() || !query.next())
        return 0.0;

    return query.value(0).toDouble();
}

int ReportManager::getTotalSessions(
    const QDateTime &from,
    const QDateTime &to) const
{
    if (!m_databaseManager)
        return 0;

    QSqlQuery query(m_databaseManager->getDatabase());

    query.prepare(
        "SELECT COUNT(*) FROM sessions "
        "WHERE start_time >= :from AND start_time <= :to"
        );

    query.bindValue(":from", from.toString(Qt::ISODateWithMs));
    query.bindValue(":to", to.toString(Qt::ISODateWithMs));

    if (!query.exec() || !query.next())
        return 0;

    return query.value(0).toInt();
}

int ReportManager::getComputerSessionCount(
    int computerId,
    const QDateTime &from,
    const QDateTime &to) const
{
    if (!m_databaseManager)
        return 0;

    QSqlQuery query(m_databaseManager->getDatabase());

    query.prepare(
        "SELECT COUNT(*) FROM sessions "
        "WHERE computer_id = :computerId "
        "AND start_time >= :from AND start_time <= :to"
        );

    query.bindValue(":computerId", computerId);
    query.bindValue(":from", from.toString(Qt::ISODateWithMs));
    query.bindValue(":to", to.toString(Qt::ISODateWithMs));

    if (!query.exec() || !query.next())
        return 0;

    return query.value(0).toInt();
}

QMap<QString, double> ReportManager::getRevenueByDay(
    const QDateTime &from,
    const QDateTime &to) const
{
    QMap<QString, double> result;

    if (!m_databaseManager)
        return result;

    QSqlQuery query(m_databaseManager->getDatabase());

    query.prepare(
        "SELECT substr(start_time, 1, 10), SUM(cost) "
        "FROM sessions "
        "WHERE start_time >= :from AND start_time <= :to "
        "GROUP BY substr(start_time, 1, 10) "
        "ORDER BY substr(start_time, 1, 10)"
        );

    query.bindValue(":from", from.toString(Qt::ISODateWithMs));
    query.bindValue(":to", to.toString(Qt::ISODateWithMs));

    if (!query.exec())
        return result;

    while (query.next()) {
        result.insert(
            query.value(0).toString(),
            query.value(1).toDouble()
            );
    }

    return result;
}

QMap<int, int> ReportManager::getComputerOccupancy(
    const QDateTime &from,
    const QDateTime &to) const
{
    QMap<int, int> result;

    if (!m_databaseManager)
        return result;

    QSqlQuery query(m_databaseManager->getDatabase());

    query.prepare(
        "SELECT computer_id, COUNT(*) "
        "FROM sessions "
        "WHERE start_time >= :from AND start_time <= :to "
        "GROUP BY computer_id "
        "ORDER BY computer_id"
        );

    query.bindValue(":from", from.toString(Qt::ISODateWithMs));
    query.bindValue(":to", to.toString(Qt::ISODateWithMs));

    if (!query.exec())
        return result;

    while (query.next()) {
        result.insert(
            query.value(0).toInt(),
            query.value(1).toInt()
            );
    }

    return result;
}