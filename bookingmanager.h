
#ifndef BOOKINGMANAGER_H
#define BOOKINGMANAGER_H

#include "booking.h"

#include <QVector>
#include <QDateTime>

class DatabaseManager;

class BookingManager
{
public:
    explicit BookingManager(DatabaseManager *databaseManager = nullptr);

    bool addBooking(const Booking &booking);
    bool removeBooking(int bookingId);

    Booking *findBooking(int bookingId);
    const Booking *findBooking(int bookingId) const;

    bool updateBookingStatus(int bookingId, Booking::Status status);

    QVector<Booking> getBookingsByUser(int userId) const;
    QVector<Booking> getAllBookings() const;

    bool isComputerAvailable(int computerId,
                             const QDateTime &startTime,
                             double durationHours,
                             int excludedBookingId = -1) const;

private:
    DatabaseManager *m_databaseManager;
    mutable Booking m_cachedBooking;
};

#endif // BOOKINGMANAGER_H
