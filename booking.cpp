
#include "booking.h"

Booking::Booking()
    : m_id(0),
    m_userId(0),
    m_computerId(0),
    m_rateId(0),
    m_durationHours(0.0),
    m_status(Status::Pending)
{
}

Booking::Booking(int id,
                 int userId,
                 int computerId,
                 int rateId,
                 const QDateTime &startTime,
                 double durationHours,
                 Status status)
    : m_id(id),
    m_userId(userId),
    m_computerId(computerId),
    m_rateId(rateId),
    m_startTime(startTime),
    m_durationHours(durationHours),
    m_status(status)
{
}

int Booking::getId() const
{
    return m_id;
}

int Booking::getUserId() const
{
    return m_userId;
}

int Booking::getComputerId() const
{
    return m_computerId;
}

int Booking::getRateId() const
{
    return m_rateId;
}

QDateTime Booking::getStartTime() const
{
    return m_startTime;
}

double Booking::getDurationHours() const
{
    return m_durationHours;
}

Booking::Status Booking::getStatus() const
{
    return m_status;
}

void Booking::setStartTime(const QDateTime &startTime)
{
    m_startTime = startTime;
}

void Booking::setDurationHours(double durationHours)
{
    if (durationHours > 0.0)
        m_durationHours = durationHours;
}

void Booking::setStatus(Status status)
{
    m_status = status;
}
