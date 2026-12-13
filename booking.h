
#ifndef BOOKING_H
#define BOOKING_H

#include <QString>
#include <QDateTime>

class Booking
{
public:
    enum class Status
    {
        Pending,
        Confirmed,
        Rejected,
        Cancelled,
        Completed
    };

    Booking();

    Booking(int id,
            int userId,
            int computerId,
            int rateId,
            const QDateTime &startTime,
            double durationHours,
            Status status);

    int getId() const;
    int getUserId() const;
    int getComputerId() const;
    int getRateId() const;
    QDateTime getStartTime() const;
    double getDurationHours() const;
    Status getStatus() const;

    void setStartTime(const QDateTime &startTime);
    void setDurationHours(double durationHours);
    void setStatus(Status status);

private:
    int m_id;
    int m_userId;
    int m_computerId;
    int m_rateId;
    QDateTime m_startTime;
    double m_durationHours;
    Status m_status;
};

#endif // BOOKING_H
