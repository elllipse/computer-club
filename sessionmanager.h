
#ifndef SESSIONMANAGER_H
#define SESSIONMANAGER_H

#include "session.h"
#include "databasemanager.h"
#include "ratemanager.h"
#include "computermanager.h"

#include <QVector>

class SessionManager
{
public:
    SessionManager(DatabaseManager *databaseManager,
                   RateManager *rateManager,
                   ComputerManager *computerManager);

    bool startSession(int userId, int computerId, int rateId);
    bool finishSession(int sessionId);

    bool updateSessionCost(int sessionId);

    Session *findSessionById(int sessionId);

    QVector<Session> getActiveSessions();
    QVector<Session> getAllSessions();

private:
    DatabaseManager *m_databaseManager;
    RateManager *m_rateManager;
    ComputerManager *m_computerManager;
};

#endif // SESSIONMANAGER_H
