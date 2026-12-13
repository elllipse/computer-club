
#include "statisticsmonitor.h"

StatisticsMonitor::StatisticsMonitor()
{
}

void StatisticsMonitor::onSessionUpdated(int sessionId,
                                         double currentCost,
                                         bool active)
{
    if (sessionId <= 0 || currentCost < 0.0)
        return;

    m_sessionCosts.insert(sessionId, currentCost);

    if (active) {
        m_activeSessionIds.insert(sessionId);
    } else {
        m_activeSessionIds.remove(sessionId);
    }
}

int StatisticsMonitor::getTotalSessions() const
{
    return m_sessionCosts.size();
}

int StatisticsMonitor::getActiveSessions() const
{
    return m_activeSessionIds.size();
}

double StatisticsMonitor::getTotalRevenue() const
{
    double total = 0.0;

    for (double cost : m_sessionCosts) {
        total += cost;
    }

    return total;
}
