
#ifndef SESSION_H
#define SESSION_H

#include <QDateTime>

#include "sessionsubject.h"

class Session
{
public:
    Session();

    Session(int id,
            int userId,
            int computerId,
            int rateId,
            const QDateTime &startTime);

    int getId() const;
    int getUserId() const;
    int getComputerId() const;
    int getRateId() const;

    QDateTime getStartTime() const;
    QDateTime getEndTime() const;

    double getCost() const;
    bool isActive() const;

    void start();
    void finish();

    void setCost(double cost);
    void updateCurrentCost(double hourlyPrice);

    double getDurationHours() const;
    double calculateCurrentCost(double hourlyPrice) const;

    void attachObserver(SessionObserver *observer);
    void detachObserver(SessionObserver *observer);

private:
    void notifyObservers();

    int m_id;
    int m_userId;
    int m_computerId;
    int m_rateId;

    QDateTime m_startTime;
    QDateTime m_endTime;

    double m_cost;
    bool m_active;

    SessionSubject m_subject;
};

#endif // SESSION_H
