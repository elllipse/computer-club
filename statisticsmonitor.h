
#ifndef STATISTICSMONITOR_H
#define STATISTICSMONITOR_H

#include "sessionobserver.h"

#include <QHash>
#include <QSet>

class StatisticsMonitor : public SessionObserver
{
public:
    StatisticsMonitor();

    void onSessionUpdated(int sessionId,
                          double currentCost,
                          bool active) override;

    int getTotalSessions() const;
    int getActiveSessions() const;
    double getTotalRevenue() const;

private:
    QHash<int, double> m_sessionCosts;
    QSet<int> m_activeSessionIds;
};

#endif // STATISTICSMONITOR_H
