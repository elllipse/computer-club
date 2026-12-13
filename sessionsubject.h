
#ifndef SESSIONSUBJECT_H
#define SESSIONSUBJECT_H

#include "sessionobserver.h"

#include <QVector>

class SessionSubject
{
public:
    void attach(SessionObserver *observer);
    void detach(SessionObserver *observer);

    void notify(int sessionId,
                double currentCost,
                bool active);

private:
    QVector<SessionObserver*> m_observers;
};

#endif // SESSIONSUBJECT_H
