
#include "session.h"

Session::Session()
    : m_id(0),
    m_userId(0),
    m_computerId(0),
    m_rateId(0),
    m_cost(0.0),
    m_active(false)
{
}

Session::Session(int id,
                 int userId,
                 int computerId,
                 int rateId,
                 const QDateTime &startTime)
    : m_id(id),
    m_userId(userId),
    m_computerId(computerId),
    m_rateId(rateId),
    m_startTime(startTime),
    m_cost(0.0),
    m_active(true)
{
}

int Session::getId() const
{
    return m_id;
}

int Session::getUserId() const
{
    return m_userId;
}

int Session::getComputerId() const
{
    return m_computerId;
}

int Session::getRateId() const
{
    return m_rateId;
}

QDateTime Session::getStartTime() const
{
    return m_startTime;
}

QDateTime Session::getEndTime() const
{
    return m_endTime;
}

double Session::getCost() const
{
    return m_cost;
}

bool Session::isActive() const
{
    return m_active;
}

void Session::start()
{
    if (!m_active) {
        m_startTime = QDateTime::currentDateTime();
        m_endTime = QDateTime();
        m_cost = 0.0;
        m_active = true;

        notifyObservers();
    }
}

void Session::finish()
{
    if (m_active) {
        m_endTime = QDateTime::currentDateTime();
        m_active = false;

        notifyObservers();
    }
}

void Session::setCost(double cost)
{
    if (cost >= 0.0) {
        m_cost = cost;
        notifyObservers();
    }
}

void Session::updateCurrentCost(double hourlyPrice)
{
    if (!m_active || hourlyPrice < 0.0)
        return;

    m_cost = calculateCurrentCost(hourlyPrice);
    notifyObservers();
}

double Session::getDurationHours() const
{
    if (!m_startTime.isValid())
        return 0.0;

    QDateTime end = m_active
                        ? QDateTime::currentDateTime()
                        : m_endTime;

    if (!end.isValid() || end < m_startTime)
        return 0.0;

    return m_startTime.msecsTo(end) / 3600000.0;
}

double Session::calculateCurrentCost(double hourlyPrice) const
{
    if (hourlyPrice < 0.0)
        return 0.0;

    return getDurationHours() * hourlyPrice;
}

void Session::attachObserver(SessionObserver *observer)
{
    m_subject.attach(observer);
}

void Session::detachObserver(SessionObserver *observer)
{
    m_subject.detach(observer);
}

void Session::notifyObservers()
{
    m_subject.notify(m_id, m_cost, m_active);
}
