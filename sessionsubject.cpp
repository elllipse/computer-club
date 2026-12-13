
#include "sessionsubject.h"

void SessionSubject::attach(SessionObserver *observer)
{
    if (observer && !m_observers.contains(observer))
        m_observers.append(observer);
}

void SessionSubject::detach(SessionObserver *observer)
{
    m_observers.removeAll(observer);
}

void SessionSubject::notify(int sessionId,
                            double currentCost,
                            bool active)
{
    for (SessionObserver *observer : m_observers) {
        if (observer) {
            observer->onSessionUpdated(
                sessionId,
                currentCost,
                active);
        }
    }
}
