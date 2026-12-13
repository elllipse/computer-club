
#ifndef SESSIONMONITOR_H
#define SESSIONMONITOR_H

#include "sessionobserver.h"

class SessionMonitor : public SessionObserver
{
public:
    SessionMonitor();

    void onSessionUpdated(int sessionId,
                          double currentCost,
                          bool active) override;

    int getLastSessionId() const;
    double getLastCost() const;
    bool isLastSessionActive() const;

private:
    int m_lastSessionId;
    double m_lastCost;
    bool m_lastActive;
};

#endif // SESSIONMONITOR_H
