
#include "bookingmanager.h"
#include "databasemanager.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QDebug>

BookingManager::BookingManager(DatabaseManager *databaseManager)
    : m_databaseManager(databaseManager)
{
}

bool BookingManager::addBooking(const Booking &booking)
{
    if (!m_databaseManager ||
        !m_databaseManager->getDatabase().isOpen()) {
        return false;
    }

    QSqlQuery query(m_databaseManager->getDatabase());

    query.prepare(
        "INSERT INTO bookings "
        "(user_id, computer_id, rate_id, start_time, duration, status) "
        "VALUES (:userId, :computerId, :rateId, :startTime, :duration, :status)"
        );

    query.bindValue(":userId", booking.getUserId());
    query.bindValue(":computerId", booking.getComputerId());
    query.bindValue(":rateId", booking.getRateId());
    query.bindValue(":startTime",
                    booking.getStartTime().toString(Qt::ISODateWithMs));
    query.bindValue(":duration", booking.getDurationHours());
    query.bindValue(":status", static_cast<int>(booking.getStatus()));

    if (!query.exec()) {
        qDebug() << "Ошибка добавления бронирования:"
                 << query.lastError().text();
        return false;
    }

    return true;
}

bool BookingManager::removeBooking(int bookingId)
{
    if (!m_databaseManager)
        return false;

    QSqlQuery query(m_databaseManager->getDatabase());

    query.prepare("DELETE FROM bookings WHERE id = :id");
    query.bindValue(":id", bookingId);

    return query.exec() && query.numRowsAffected() > 0;
}

Booking *BookingManager::findBooking(int bookingId)
{
    if (!m_databaseManager)
        return nullptr;

    QSqlQuery query(m_databaseManager->getDatabase());

    query.prepare(
        "SELECT id, user_id, computer_id, rate_id, start_time, "
        "duration, status FROM bookings WHERE id = :id"
        );

    query.bindValue(":id", bookingId);

    if (!query.exec() || !query.next())
        return nullptr;

    QDateTime startTime = QDateTime::fromString(
        query.value("start_time").toString(), Qt::ISODateWithMs);

    if (!startTime.isValid()) {
        startTime = QDateTime::fromString(
            query.value("start_time").toString(), Qt::ISODate);
    }

    m_cachedBooking = Booking(
        query.value("id").toInt(),
        query.value("user_id").toInt(),
        query.value("computer_id").toInt(),
        query.value("rate_id").toInt(),
        startTime,
        query.value("duration").toDouble(),
        static_cast<Booking::Status>(query.value("status").toInt())
        );

    return &m_cachedBooking;
}

const Booking *BookingManager::findBooking(int bookingId) const
{
    return const_cast<BookingManager *>(this)->findBooking(bookingId);
}

bool BookingManager::updateBookingStatus(
    int bookingId,
    Booking::Status status)
{
    if (!m_databaseManager)
        return false;

    QSqlQuery query(m_databaseManager->getDatabase());

    query.prepare(
        "UPDATE bookings SET status = :status WHERE id = :id"
        );

    query.bindValue(":status", static_cast<int>(status));
    query.bindValue(":id", bookingId);

    return query.exec() && query.numRowsAffected() > 0;
}

QVector<Booking> BookingManager::getBookingsByUser(int userId) const
{
    QVector<Booking> bookings;

    if (!m_databaseManager)
        return bookings;

    QSqlQuery query(m_databaseManager->getDatabase());

    query.prepare(
        "SELECT id, user_id, computer_id, rate_id, start_time, "
        "duration, status FROM bookings "
        "WHERE user_id = :userId ORDER BY start_time DESC"
        );

    query.bindValue(":userId", userId);

    if (!query.exec()) {
        qDebug() << "Ошибка получения бронирований:"
                 << query.lastError().text();
        return bookings;
    }

    while (query.next()) {
        QDateTime startTime = QDateTime::fromString(
            query.value("start_time").toString(), Qt::ISODateWithMs);

        if (!startTime.isValid()) {
            startTime = QDateTime::fromString(
                query.value("start_time").toString(), Qt::ISODate);
        }

        bookings.append(Booking(
            query.value("id").toInt(),
            query.value("user_id").toInt(),
            query.value("computer_id").toInt(),
            query.value("rate_id").toInt(),
            startTime,
            query.value("duration").toDouble(),
            static_cast<Booking::Status>(query.value("status").toInt())
            ));
    }

    return bookings;
}

QVector<Booking> BookingManager::getAllBookings() const
{
    QVector<Booking> bookings;

    if (!m_databaseManager)
        return bookings;

    QSqlQuery query(m_databaseManager->getDatabase());

    if (!query.exec(
            "SELECT id, user_id, computer_id, rate_id, start_time, "
            "duration, status FROM bookings ORDER BY start_time DESC")) {
        qDebug() << "Ошибка получения списка бронирований:"
                 << query.lastError().text();
        return bookings;
    }

    while (query.next()) {
        QDateTime startTime = QDateTime::fromString(
            query.value("start_time").toString(), Qt::ISODateWithMs);

        if (!startTime.isValid()) {
            startTime = QDateTime::fromString(
                query.value("start_time").toString(), Qt::ISODate);
        }

        bookings.append(Booking(
            query.value("id").toInt(),
            query.value("user_id").toInt(),
            query.value("computer_id").toInt(),
            query.value("rate_id").toInt(),
            startTime,
            query.value("duration").toDouble(),
            static_cast<Booking::Status>(query.value("status").toInt())
            ));
    }

    return bookings;
}

bool BookingManager::isComputerAvailable(
    int computerId,
    const QDateTime &startTime,
    double durationHours,
    int excludedBookingId) const
{
    if (!startTime.isValid() || durationHours <= 0)
        return false;

    QDateTime endTime = startTime.addSecs(
        static_cast<qint64>(durationHours * 3600));

    const QVector<Booking> bookings = getAllBookings();

    for (const Booking &booking : bookings) {
        if (booking.getComputerId() != computerId ||
            booking.getId() == excludedBookingId) {
            continue;
        }

        if (booking.getStatus() != Booking::Status::Pending &&
            booking.getStatus() != Booking::Status::Confirmed) {
            continue;
        }

        QDateTime existingStart = booking.getStartTime();

        QDateTime existingEnd = existingStart.addSecs(
            static_cast<qint64>(booking.getDurationHours() * 3600));

        if (startTime < existingEnd && endTime > existingStart)
            return false;
    }

    return true;
}
