#ifndef APPCONTROLLER_H
#define APPCONTROLLER_H

#include <QObject>
#include <QString>
#include <QVariantList>
#include <QVariantMap>

#include "databasemanager.h"
#include "usermanager.h"
#include "authenticationmanager.h"
#include "bookingmanager.h"
#include "computermanager.h"
#include "ratemanager.h"
#include "sessionmanager.h"
#include "reportmanager.h"
#include "user.h"

class AppController : public QObject
{
    Q_OBJECT

    Q_PROPERTY(bool loggedIn READ loggedIn NOTIFY userChanged)
    Q_PROPERTY(bool isAdmin READ isAdmin NOTIFY userChanged)
    Q_PROPERTY(QString currentUserName READ currentUserName NOTIFY userChanged)
    Q_PROPERTY(QString statusMessage READ statusMessage NOTIFY statusMessageChanged)

public:
    explicit AppController(QObject *parent = nullptr);
    ~AppController();

    bool loggedIn() const;
    bool isAdmin() const;
    QString currentUserName() const;
    QString statusMessage() const;

    Q_INVOKABLE bool login(const QString &email,
                           const QString &password);

    Q_INVOKABLE bool registerUser(const QString &name,
                                  const QString &email,
                                  const QString &password);

    Q_INVOKABLE void logout();

    Q_INVOKABLE QVariantList getComputers() const;
    Q_INVOKABLE QVariantList getRates() const;

    Q_INVOKABLE bool createBooking(int computerId,
                                   int rateId,
                                   const QString &startTime,
                                   double durationHours);

    Q_INVOKABLE QVariantList getMyBookings() const;
    Q_INVOKABLE QVariantList getBookingHistory() const;
    Q_INVOKABLE bool cancelBooking(int bookingId);

    // Административные методы бронирования
    Q_INVOKABLE QVariantList getAllBookingsForAdmin() const;
    Q_INVOKABLE bool setBookingStatus(int bookingId, int status);

    // Управление компьютерами
    Q_INVOKABLE bool addComputer(const QString &name,
                                 const QString &specifications,
                                 int status);

    Q_INVOKABLE bool updateComputer(int computerId,
                                    const QString &name,
                                    const QString &specifications,
                                    int status);

    Q_INVOKABLE bool removeComputer(int computerId);

    // Управление тарифами
    Q_INVOKABLE bool addRate(const QString &name,
                             double hourlyPrice,
                             const QString &description);

    Q_INVOKABLE bool updateRate(int rateId,
                                const QString &name,
                                double hourlyPrice,
                                const QString &description);

    Q_INVOKABLE bool removeRate(int rateId);

    // Управление игровыми сессиями
    Q_INVOKABLE QVariantList getClientsForAdmin() const;
    Q_INVOKABLE QVariantList getActiveSessionsForAdmin() const;
    Q_INVOKABLE bool startSession(int userId,
                                  int computerId,
                                  int rateId);
    Q_INVOKABLE bool finishSession(int sessionId);

    // Статистика по фактическим игровым сессиям
    Q_INVOKABLE QVariantMap getSessionStatistics(
        const QString &from,
        const QString &to) const;

    // Экспорт данных базы в JSON
    Q_INVOKABLE bool exportDataToJson(const QString &filePath);

signals:
    void userChanged();
    void statusMessageChanged();
    void bookingsChanged();

private:
    void setStatusMessage(const QString &message);
    QVariantMap bookingToMap(const Booking &booking) const;

    DatabaseManager *m_databaseManager;
    UserManager *m_userManager;
    AuthenticationManager *m_authenticationManager;
    BookingManager *m_bookingManager;
    ComputerManager *m_computerManager;
    RateManager *m_rateManager;
    SessionManager *m_sessionManager;
    ReportManager *m_reportManager;

    User *m_currentUser;
    QString m_statusMessage;
};

#endif // APPCONTROLLER_H
