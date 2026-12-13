
#include "sessionmonitor.h"

SessionMonitor::SessionMonitor()
    : m_lastSessionId(0),
    m_lastCost(0.0),
    m_lastActive(false)
{
}

void SessionMonitor::onSessionUpdated(int sessionId,
                                      double currentCost,
                                      bool active)
{
    m_lastSessionId = sessionId;
    m_lastCost = currentCost;
    m_lastActive = active;
}

int SessionMonitor::getLastSessionId() const
{
    return m_lastSessionId;
}

double SessionMonitor::getLastCost() const
{
    return m_lastCost;
}

bool SessionMonitor::isLastSessionActive() const
{
    return m_lastActive;
}
