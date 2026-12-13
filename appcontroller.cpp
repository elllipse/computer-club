
#include "appcontroller.h"

#include "computer.h"
#include "rate.h"
#include "session.h"

#include <QDir>
#include <QStandardPaths>
#include <QDateTime>
#include <QVariantList>
#include <QVariantMap>
#include <QMap>

AppController::AppController(QObject *parent)
    : QObject(parent),
    m_databaseManager(new DatabaseManager()),
    m_userManager(nullptr),
    m_authenticationManager(nullptr),
    m_bookingManager(nullptr),
    m_computerManager(nullptr),
    m_rateManager(nullptr),
    m_sessionManager(nullptr),
    m_reportManager(nullptr),
    m_currentUser(nullptr)
{
    QString dataPath = QStandardPaths::writableLocation(
        QStandardPaths::AppDataLocation
        );

    if (!QDir().mkpath(dataPath)) {
        setStatusMessage("Не удалось создать папку приложения");
        return;
    }

    QString databasePath = dataPath + "/computerclub.db";

    if (!m_databaseManager->connect(databasePath)) {
        setStatusMessage("Не удалось подключиться к базе данных");
        return;
    }

    if (!m_databaseManager->createTables()) {
        setStatusMessage("Не удалось создать таблицы базы данных");
        return;
    }

    m_userManager = new UserManager(m_databaseManager);
    m_authenticationManager =
        new AuthenticationManager(m_userManager);

    m_bookingManager = new BookingManager(m_databaseManager);
    m_computerManager = new ComputerManager(m_databaseManager);
    m_rateManager = new RateManager(m_databaseManager);
    m_sessionManager = new SessionManager(
        m_databaseManager, m_rateManager, m_computerManager);
    m_reportManager = new ReportManager(m_databaseManager);

    // Создание администратора, если его ещё нет
    bool adminExists = false;

    const QVector<User> users = m_userManager->getAllUsers();

    for (const User &user : users) {
        if (user.isAdmin()) {
            adminExists = true;
            break;
        }
    }

    if (!adminExists) {
        User admin(
            0,
            "Администратор",
            "admin@computerclub.local",
            "Admin123!",
            User::Role::Admin
            );

        if (!m_userManager->registerUser(admin)) {
            setStatusMessage(
                "Не удалось создать учётную запись администратора"
                );
            return;
        }
    }

    if (m_computerManager->getAllComputers().isEmpty()) {
        m_computerManager->addComputer(
            Computer(0, "PC-01",
                     "Intel Core i5, RTX 3060, RAM 16 GB",
                     Computer::Status::Available));

        m_computerManager->addComputer(
            Computer(0, "PC-02",
                     "Intel Core i5, RTX 3060, RAM 16 GB",
                     Computer::Status::Available));

        m_computerManager->addComputer(
            Computer(0, "PC-03",
                     "Intel Core i7, RTX 4060, RAM 32 GB",
                     Computer::Status::Available));

        m_computerManager->addComputer(
            Computer(0, "PC-04",
                     "Intel Core i7, RTX 4060, RAM 32 GB",
                     Computer::Status::Available));

        m_computerManager->addComputer(
            Computer(0, "PC-05",
                     "Intel Core i9, RTX 4070, RAM 32 GB",
                     Computer::Status::Available));

        m_computerManager->addComputer(
            Computer(0, "PC-06",
                     "Intel Core i9, RTX 4070, RAM 32 GB",
                     Computer::Status::Available));
    }

    if (m_rateManager->getAllRates().isEmpty()) {
        m_rateManager->addRate(
            Rate(0, "Стандарт", 100.0,
                 "Стандартный тариф"));

        m_rateManager->addRate(
            Rate(0, "Премиум", 150.0,
                 "Повышенная производительность"));

        m_rateManager->addRate(
            Rate(0, "Ночной", 80.0,
                 "Специальный ночной тариф"));
    }

    setStatusMessage("База данных подключена");
}

AppController::~AppController()
{
    delete m_currentUser;
    delete m_reportManager;
    delete m_sessionManager;
    delete m_rateManager;
    delete m_computerManager;
    delete m_bookingManager;
    delete m_authenticationManager;
    delete m_userManager;
    delete m_databaseManager;
}

bool AppController::loggedIn() const
{
    return m_currentUser != nullptr;
}

bool AppController::isAdmin() const
{
    return m_currentUser && m_currentUser->isAdmin();
}

QString AppController::currentUserName() const
{
    return m_currentUser ? m_currentUser->getName() : QString();
}

QString AppController::statusMessage() const
{
    return m_statusMessage;
}

bool AppController::login(const QString &email,
                          const QString &password)
{
    if (!m_authenticationManager) {
        setStatusMessage("База данных недоступна");
        return false;
    }

    User *user = m_authenticationManager->login(email, password);

    if (!user) {
        setStatusMessage("Неверный email или пароль");
        return false;
    }

    delete m_currentUser;
    m_currentUser = user;

    setStatusMessage("Вход выполнен успешно");
    emit userChanged();

    return true;
}

bool AppController::registerUser(const QString &name,
                                 const QString &email,
                                 const QString &password)
{
    if (!m_authenticationManager) {
        setStatusMessage("База данных недоступна");
        return false;
    }

    if (!m_authenticationManager->registerUser(
            name, email, password)) {
        setStatusMessage("Не удалось зарегистрировать пользователя");
        return false;
    }

    setStatusMessage("Регистрация прошла успешно");
    return true;
}

void AppController::logout()
{
    if (!m_currentUser)
        return;

    delete m_currentUser;
    m_currentUser = nullptr;

    setStatusMessage("Вы вышли из аккаунта");
    emit userChanged();
}

QVariantList AppController::getComputers() const
{
    QVariantList result;

    if (!m_computerManager)
        return result;

    const QVector<Computer> computers =
        m_computerManager->getAllComputers();

    for (const Computer &computer : computers) {
        QVariantMap item;
        item["id"] = computer.getId();
        item["name"] = computer.getName();
        item["specifications"] = computer.getSpecifications();
        item["available"] = computer.isAvailable();
        item["status"] = static_cast<int>(computer.getStatus());

        result.append(item);
    }

    return result;
}

QVariantList AppController::getRates() const
{
    QVariantList result;

    if (!m_rateManager)
        return result;

    const QVector<Rate> rates = m_rateManager->getAllRates();

    for (const Rate &rate : rates) {
        QVariantMap item;
        item["id"] = rate.getId();
        item["name"] = rate.getName();
        item["price"] = rate.getHourlyPrice();
        item["description"] = rate.getDescription();

        result.append(item);
    }

    return result;
}

bool AppController::createBooking(int computerId,
                                  int rateId,
                                  const QString &startTime,
                                  double durationHours)
{
    if (!m_currentUser || !m_bookingManager) {
        setStatusMessage("Сначала войдите в аккаунт");
        return false;
    }

    if (computerId <= 0 || rateId <= 0 || durationHours <= 0) {
        setStatusMessage("Проверьте параметры бронирования");
        return false;
    }

    QDateTime dateTime = QDateTime::fromString(
        startTime, Qt::ISODate
        );

    if (!dateTime.isValid() ||
        dateTime <= QDateTime::currentDateTime()) {
        setStatusMessage("Укажите корректную будущую дату и время");
        return false;
    }

    Computer *computer =
        m_computerManager->findComputerById(computerId);

    Rate *rate =
        m_rateManager->findRateById(rateId);

    if (!computer || !rate || !computer->isAvailable()) {
        delete computer;
        delete rate;
        setStatusMessage("Компьютер или тариф недоступен");
        return false;
    }

    delete computer;
    delete rate;

    if (!m_bookingManager->isComputerAvailable(
            computerId, dateTime, durationHours)) {
        setStatusMessage("На это время компьютер уже забронирован");
        return false;
    }

    Booking booking(
        0,
        m_currentUser->getId(),
        computerId,
        rateId,
        dateTime,
        durationHours,
        Booking::Status::Pending
        );

    if (!m_bookingManager->addBooking(booking)) {
        setStatusMessage("Не удалось сохранить бронирование");
        return false;
    }

    setStatusMessage("Заявка на бронирование создана");
    emit bookingsChanged();

    return true;
}

QVariantMap AppController::bookingToMap(const Booking &booking) const
{
    QString status;

    switch (booking.getStatus()) {
    case Booking::Status::Pending:
        status = "Ожидает подтверждения";
        break;
    case Booking::Status::Confirmed:
        status = "Подтверждено";
        break;
    case Booking::Status::Rejected:
        status = "Отклонено";
        break;
    case Booking::Status::Cancelled:
        status = "Отменено";
        break;
    case Booking::Status::Completed:
        status = "Завершено";
        break;
    }

    QVariantMap item;
    item["id"] = booking.getId();
    item["computerId"] = booking.getComputerId();
    item["rateId"] = booking.getRateId();
    item["startTime"] =
        booking.getStartTime().toString("dd.MM.yyyy hh:mm");
    item["duration"] = booking.getDurationHours();
    item["status"] = status;

    return item;
}

QVariantList AppController::getMyBookings() const
{
    QVariantList result;

    if (!m_currentUser || !m_bookingManager)
        return result;

    const QVector<Booking> bookings =
        m_bookingManager->getBookingsByUser(m_currentUser->getId());

    for (const Booking &booking : bookings) {
        if (booking.getStatus() == Booking::Status::Pending ||
            booking.getStatus() == Booking::Status::Confirmed) {
            result.append(bookingToMap(booking));
        }
    }

    return result;
}

QVariantList AppController::getBookingHistory() const
{
    QVariantList result;

    if (!m_currentUser || !m_bookingManager)
        return result;

    const QVector<Booking> bookings =
        m_bookingManager->getBookingsByUser(m_currentUser->getId());

    for (const Booking &booking : bookings) {
        if (booking.getStatus() == Booking::Status::Rejected ||
            booking.getStatus() == Booking::Status::Cancelled ||
            booking.getStatus() == Booking::Status::Completed) {
            result.append(bookingToMap(booking));
        }
    }

    return result;
}

bool AppController::cancelBooking(int bookingId)
{
    if (!m_currentUser || !m_bookingManager) {
        setStatusMessage("Сначала войдите в аккаунт");
        return false;
    }

    Booking *booking = m_bookingManager->findBooking(bookingId);

    if (!booking || booking->getUserId() != m_currentUser->getId()) {
        setStatusMessage("Бронирование не найдено");
        return false;
    }

    if (booking->getStatus() != Booking::Status::Pending &&
        booking->getStatus() != Booking::Status::Confirmed) {
        setStatusMessage("Это бронирование нельзя отменить");
        return false;
    }

    if (!m_bookingManager->updateBookingStatus(
            bookingId, Booking::Status::Cancelled)) {
        setStatusMessage("Не удалось отменить бронирование");
        return false;
    }

    setStatusMessage("Бронирование отменено");
    emit bookingsChanged();

    return true;
}

// Получение всех заявок для администратора
QVariantList AppController::getAllBookingsForAdmin() const
{
    QVariantList result;

    if (!m_currentUser || !m_currentUser->isAdmin() ||
        !m_bookingManager || !m_userManager ||
        !m_computerManager || !m_rateManager) {
        return result;
    }

    const QVector<Booking> bookings =
        m_bookingManager->getAllBookings();

    for (const Booking &booking : bookings) {
        User *user =
            m_userManager->findUserById(booking.getUserId());

        Computer *computer =
            m_computerManager->findComputerById(
                booking.getComputerId());

        Rate *rate =
            m_rateManager->findRateById(booking.getRateId());

        QVariantMap item = bookingToMap(booking);

        item["userName"] = user ? user->getName() : "Неизвестный клиент";
        item["computerName"] = computer
                                   ? computer->getName() : "Неизвестный компьютер";
        item["rateName"] = rate
                               ? rate->getName() : "Неизвестный тариф";
        item["hourlyPrice"] = rate
                                  ? rate->getHourlyPrice() : 0.0;
        item["email"] = user ? user->getEmail() : "";

        delete user;
        delete computer;
        delete rate;

        result.append(item);
    }

    return result;
}

// Изменение статуса заявки администратором
bool AppController::setBookingStatus(int bookingId, int status)
{
    if (!m_currentUser || !m_currentUser->isAdmin() ||
        !m_bookingManager) {
        setStatusMessage("Недостаточно прав");
        return false;
    }

    if (status != static_cast<int>(Booking::Status::Confirmed) &&
        status != static_cast<int>(Booking::Status::Rejected)) {
        setStatusMessage("Недопустимый статус заявки");
        return false;
    }

    Booking *booking = m_bookingManager->findBooking(bookingId);

    if (!booking) {
        setStatusMessage("Заявка не найдена");
        return false;
    }

    if (booking->getStatus() != Booking::Status::Pending) {
        setStatusMessage("Эта заявка уже обработана");
        return false;
    }

    if (!m_bookingManager->updateBookingStatus(
            bookingId, static_cast<Booking::Status>(status))) {
        setStatusMessage("Не удалось изменить статус заявки");
        return false;
    }

    setStatusMessage(
        status == static_cast<int>(Booking::Status::Confirmed)
            ? "Бронирование подтверждено"
            : "Бронирование отклонено"
        );

    emit bookingsChanged();

    return true;
}

// Добавление компьютера
bool AppController::addComputer(const QString &name,
                                const QString &specifications,
                                int status)
{
    if (!m_currentUser || !m_currentUser->isAdmin() ||
        !m_computerManager) {
        setStatusMessage("Недостаточно прав");
        return false;
    }

    if (name.trimmed().isEmpty() || status < 0 || status > 2) {
        setStatusMessage("Проверьте данные компьютера");
        return false;
    }

    Computer computer(
        0,
        name.trimmed(),
        specifications,
        static_cast<Computer::Status>(status)
        );

    if (!m_computerManager->addComputer(computer)) {
        setStatusMessage("Не удалось добавить компьютер");
        return false;
    }

    setStatusMessage("Компьютер успешно добавлен");
    emit bookingsChanged();

    return true;
}

// Изменение компьютера
bool AppController::updateComputer(int computerId,
                                   const QString &name,
                                   const QString &specifications,
                                   int status)
{
    if (!m_currentUser || !m_currentUser->isAdmin() ||
        !m_computerManager) {
        setStatusMessage("Недостаточно прав");
        return false;
    }

    if (computerId <= 0 || name.trimmed().isEmpty() ||
        status < 0 || status > 2) {
        setStatusMessage("Проверьте данные компьютера");
        return false;
    }

    Computer computer(
        computerId,
        name.trimmed(),
        specifications,
        static_cast<Computer::Status>(status)
        );

    if (!m_computerManager->updateComputer(computer)) {
        setStatusMessage("Не удалось изменить компьютер");
        return false;
    }

    setStatusMessage("Данные компьютера обновлены");
    emit bookingsChanged();

    return true;
}

// Удаление компьютера
bool AppController::removeComputer(int computerId)
{
    if (!m_currentUser || !m_currentUser->isAdmin() ||
        !m_computerManager) {
        setStatusMessage("Недостаточно прав");
        return false;
    }

    if (!m_computerManager->removeComputer(computerId)) {
        setStatusMessage(
            "Не удалось удалить компьютер. Возможно, он используется в бронированиях"
            );
        return false;
    }

    setStatusMessage("Компьютер удалён");
    emit bookingsChanged();

    return true;
}

// Добавление тарифа
bool AppController::addRate(const QString &name,
                            double hourlyPrice,
                            const QString &description)
{
    if (!m_currentUser || !m_currentUser->isAdmin() ||
        !m_rateManager) {
        setStatusMessage("Недостаточно прав");
        return false;
    }

    if (name.trimmed().isEmpty() || hourlyPrice < 0.0) {
        setStatusMessage("Проверьте данные тарифа");
        return false;
    }

    Rate rate(
        0,
        name.trimmed(),
        hourlyPrice,
        description
        );

    if (!m_rateManager->addRate(rate)) {
        setStatusMessage("Не удалось добавить тариф");
        return false;
    }

    setStatusMessage("Тариф успешно добавлен");
    emit bookingsChanged();

    return true;
}

// Изменение тарифа
bool AppController::updateRate(int rateId,
                               const QString &name,
                               double hourlyPrice,
                               const QString &description)
{
    if (!m_currentUser || !m_currentUser->isAdmin() ||
        !m_rateManager) {
        setStatusMessage("Недостаточно прав");
        return false;
    }

    if (rateId <= 0 || name.trimmed().isEmpty() ||
        hourlyPrice < 0.0) {
        setStatusMessage("Проверьте данные тарифа");
        return false;
    }

    Rate rate(
        rateId,
        name.trimmed(),
        hourlyPrice,
        description
        );

    if (!m_rateManager->updateRate(rate)) {
        setStatusMessage("Не удалось изменить тариф");
        return false;
    }

    setStatusMessage("Тариф обновлён");
    emit bookingsChanged();

    return true;
}

// Удаление тарифа
bool AppController::removeRate(int rateId)
{
    if (!m_currentUser || !m_currentUser->isAdmin() ||
        !m_rateManager) {
        setStatusMessage("Недостаточно прав");
        return false;
    }

    if (!m_rateManager->removeRate(rateId)) {
        setStatusMessage(
            "Не удалось удалить тариф. Возможно, он используется в бронированиях"
            );
        return false;
    }

    setStatusMessage("Тариф удалён");
    emit bookingsChanged();

    return true;
}

void AppController::setStatusMessage(const QString &message)
{
    if (m_statusMessage == message)
        return;

    m_statusMessage = message;
    emit statusMessageChanged();
}

// Получение списка клиентов для панели администратора
QVariantList AppController::getClientsForAdmin() const
{
    QVariantList result;

    if (!m_currentUser || !m_currentUser->isAdmin() || !m_userManager)
        return result;

    const QVector<User> users = m_userManager->getAllUsers();
    for (const User &user : users) {
        if (user.isAdmin())
            continue;

        QVariantMap item;
        item["id"] = user.getId();
        item["name"] = user.getName();
        item["email"] = user.getEmail();
        result.append(item);
    }

    return result;
}

// Получение активных игровых сессий для панели администратора
QVariantList AppController::getActiveSessionsForAdmin() const
{
    QVariantList result;

    if (!m_currentUser || !m_currentUser->isAdmin() ||
        !m_sessionManager || !m_userManager ||
        !m_computerManager || !m_rateManager) {
        return result;
    }

    const QVector<Session> sessions = m_sessionManager->getActiveSessions();
    for (const Session &session : sessions) {
        User *user = m_userManager->findUserById(session.getUserId());
        Computer *computer =
            m_computerManager->findComputerById(session.getComputerId());
        Rate *rate = m_rateManager->findRateById(session.getRateId());

        QVariantMap item;
        item["id"] = session.getId();
        item["userId"] = session.getUserId();
        item["computerId"] = session.getComputerId();
        item["rateId"] = session.getRateId();
        item["userName"] = user ? user->getName() : "Неизвестный клиент";
        item["computerName"] = computer ? computer->getName() : "Неизвестный компьютер";
        item["rateName"] = rate ? rate->getName() : "Неизвестный тариф";
        item["startTime"] = session.getStartTime().toString("dd.MM.yyyy hh:mm:ss");
        item["cost"] = session.getCost();

        delete user;
        delete computer;
        delete rate;

        result.append(item);
    }

    return result;
}

// Запуск игровой сессии администратором
bool AppController::startSession(int userId,
                                 int computerId,
                                 int rateId)
{
    if (!m_currentUser || !m_currentUser->isAdmin() ||
        !m_sessionManager) {
        setStatusMessage("Недостаточно прав");
        return false;
    }

    if (userId <= 0 || computerId <= 0 || rateId <= 0) {
        setStatusMessage("Проверьте данные игровой сессии");
        return false;
    }

    if (!m_sessionManager->startSession(userId, computerId, rateId)) {
        setStatusMessage("Не удалось начать игровую сессию");
        return false;
    }

    setStatusMessage("Игровая сессия начата");
    emit bookingsChanged();
    return true;
}

// Завершение игровой сессии администратором
bool AppController::finishSession(int sessionId)
{
    if (!m_currentUser || !m_currentUser->isAdmin() ||
        !m_sessionManager) {
        setStatusMessage("Недостаточно прав");
        return false;
    }

    if (sessionId <= 0 || !m_sessionManager->finishSession(sessionId)) {
        setStatusMessage("Не удалось завершить игровую сессию");
        return false;
    }

    setStatusMessage("Игровая сессия завершена");
    emit bookingsChanged();
    return true;
}

// Получение статистики по фактическим сессиям за выбранный период
QVariantMap AppController::getSessionStatistics(
    const QString &from,
    const QString &to) const
{
    QVariantMap result;

    if (!m_currentUser || !m_currentUser->isAdmin() || !m_reportManager)
        return result;

    QDateTime fromDate = QDateTime::fromString(from, Qt::ISODateWithMs);
    if (!fromDate.isValid())
        fromDate = QDateTime::fromString(from, Qt::ISODate);

    QDateTime toDate = QDateTime::fromString(to, Qt::ISODateWithMs);
    if (!toDate.isValid())
        toDate = QDateTime::fromString(to, Qt::ISODate);

    if (!fromDate.isValid() || !toDate.isValid() || fromDate > toDate)
        return result;

    result["totalRevenue"] = m_reportManager->getTotalRevenue(fromDate, toDate);
    result["totalSessions"] = m_reportManager->getTotalSessions(fromDate, toDate);

    QVariantList revenueByDay;
    const QMap<QString, double> dailyRevenue =
        m_reportManager->getRevenueByDay(fromDate, toDate);

    for (auto it = dailyRevenue.cbegin(); it != dailyRevenue.cend(); ++it) {
        QVariantMap item;
        item["date"] = it.key();
        item["revenue"] = it.value();
        revenueByDay.append(item);
    }
    result["revenueByDay"] = revenueByDay;

    QVariantList computerOccupancy;
    const QMap<int, int> occupancy =
        m_reportManager->getComputerOccupancy(fromDate, toDate);

    for (auto it = occupancy.cbegin(); it != occupancy.cend(); ++it) {
        QVariantMap item;
        item["computerId"] = it.key();
        item["sessions"] = it.value();
        computerOccupancy.append(item);
    }
    result["computerOccupancy"] = computerOccupancy;

    return result;
}

// Экспорт данных приложения в JSON-файл
bool AppController::exportDataToJson(const QString &filePath)
{
    if (!m_currentUser || !m_currentUser->isAdmin()) {
        setStatusMessage("Экспорт доступен только администратору");
        return false;
    }

    if (!m_databaseManager) {
        setStatusMessage("База данных недоступна");
        return false;
    }

    if (!m_databaseManager->exportToJson(filePath)) {
        setStatusMessage("Не удалось экспортировать данные в JSON");
        return false;
    }

    setStatusMessage("Данные успешно экспортированы в JSON");
    return true;
}
