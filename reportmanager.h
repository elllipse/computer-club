#ifndef REPORTMANAGER_H
#define REPORTMANAGER_H

#include <QDateTime>
#include <QMap>
#include <QSqlQuery>

class DatabaseManager;

class ReportManager
{
public:
    explicit ReportManager(DatabaseManager *databaseManager);

    double getTotalRevenue(const QDateTime &from,
                           const QDateTime &to) const;

    int getTotalSessions(const QDateTime &from,
                         const QDateTime &to) const;

    int getComputerSessionCount(int computerId,
                                const QDateTime &from,
                                const QDateTime &to) const;

    QMap<QString, double> getRevenueByDay(
        const QDateTime &from,
        const QDateTime &to) const;

    QMap<int, int> getComputerOccupancy(
        const QDateTime &from,
        const QDateTime &to) const;

private:
    DatabaseManager *m_databaseManager;
};

#endif