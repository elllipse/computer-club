
#include "bookingvalidator.h"

BookingValidator::BookingValidator(
    BookingManager *bookingManager,
    ComputerManager *computerManager,
    RateManager *rateManager)
    : m_bookingManager(bookingManager),
    m_computerManager(computerManager),
    m_rateManager(rateManager)
{
}

bool BookingValidator::validate(const Booking &booking) const
{
    if (!m_bookingManager ||
        !m_computerManager ||
        !m_rateManager) {
        return false;
    }

    if (booking.getUserId() <= 0 ||
        booking.getComputerId() <= 0 ||
        booking.getRateId() <= 0 ||
        booking.getDurationHours() <= 0 ||
        !booking.getStartTime().isValid() ||
        booking.getStartTime() <= QDateTime::currentDateTime()) {
        return false;
    }

    Computer *computer =
        m_computerManager->findComputerById(booking.getComputerId());

    Rate *rate =
        m_rateManager->findRateById(booking.getRateId());

    if (!computer || !rate) {
        delete computer;
        delete rate;
        return false;
    }

    bool available = computer->isAvailable();

    delete computer;
    delete rate;

    if (!available)
        return false;

    QDateTime newStart = booking.getStartTime();
    QDateTime newEnd = newStart.addSecs(
        static_cast<qint64>(booking.getDurationHours() * 3600)
        );

    QVector<Booking> bookings = m_bookingManager->getAllBookings();

    for (const Booking &existing : bookings) {
        if (existing.getComputerId() != booking.getComputerId())
            continue;

        if (existing.getStatus() != Booking::Status::Pending &&
            existing.getStatus() != Booking::Status::Confirmed) {
            continue;
        }

        QDateTime existingStart = existing.getStartTime();
        QDateTime existingEnd = existingStart.addSecs(
            static_cast<qint64>(existing.getDurationHours() * 3600)
            );

        if (newStart < existingEnd && newEnd > existingStart)
            return false;
    }

    return true;
}
