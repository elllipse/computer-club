
#include "sessionmanager.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QDateTime>
#include <QVariant>
#include <QDebug>

SessionManager::SessionManager(DatabaseManager *databaseManager,
                               RateManager *rateManager,
                               ComputerManager *computerManager)
    : m_databaseManager(databaseManager),
    m_rateManager(rateManager),
    m_computerManager(computerManager)
{
}

bool SessionManager::startSession(int userId,
                                  int computerId,
                                  int rateId)
{
    if (!m_databaseManager ||
        !m_databaseManager->getDatabase().isOpen() ||
        !m_rateManager ||
        !m_computerManager ||
        userId <= 0) {
        return false;
    }

    Computer *computer = m_computerManager->findComputerById(computerId);
    Rate *rate = m_rateManager->findRateById(rateId);

    if (!computer || !rate || !computer->isAvailable()) {
        delete computer;
        delete rate;
        return false;
    }

    delete computer;
    delete rate;

    QSqlQuery query(m_databaseManager->getDatabase());

    query.prepare(
        "INSERT INTO sessions "
        "(user_id, computer_id, rate_id, start_time, "
        "end_time, cost, active) "
        "VALUES (:userId, :computerId, :rateId, "
        ":startTime, NULL, 0, 1)"
        );

    query.bindValue(":userId", userId);
    query.bindValue(":computerId", computerId);
    query.bindValue(":rateId", rateId);
    query.bindValue(":startTime",
                    QDateTime::currentDateTime().toString(Qt::ISODateWithMs));

    if (!query.exec()) {
        qDebug() << "Ошибка начала сессии:" << query.lastError().text();
        return false;
    }

    if (!m_computerManager->updateComputerStatus(
            computerId, Computer::Status::Occupied)) {
        qDebug() << "Не удалось изменить статус компьютера";
        return false;
    }

    return true;
}

bool SessionManager::finishSession(int sessionId)
{
    if (!m_databaseManager ||
        !m_databaseManager->getDatabase().isOpen() ||
        !m_computerManager) {
        return false;
    }

    QSqlQuery selectQuery(m_databaseManager->getDatabase());

    selectQuery.prepare(
        "SELECT computer_id, rate_id, start_time "
        "FROM sessions "
        "WHERE id = :id AND active = 1"
        );

    selectQuery.bindValue(":id", sessionId);

    if (!selectQuery.exec() || !selectQuery.next())
        return false;

    int computerId = selectQuery.value("computer_id").toInt();
    int rateId = selectQuery.value("rate_id").toInt();

    QDateTime startTime = QDateTime::fromString(
        selectQuery.value("start_time").toString(),
        Qt::ISODateWithMs
        );

    if (!startTime.isValid()) {
        startTime = QDateTime::fromString(
            selectQuery.value("start_time").toString(),
            Qt::ISODate
            );
    }

    Rate *rate = m_rateManager->findRateById(rateId);

    if (!rate || !startTime.isValid()) {
        delete rate;
        return false;
    }

    QDateTime endTime = QDateTime::currentDateTime();

    double hours = startTime.msecsTo(endTime) / 3600000.0;
    double cost = rate->getHourlyPrice() * hours;

    delete rate;

    QSqlQuery updateQuery(m_databaseManager->getDatabase());

    updateQuery.prepare(
        "UPDATE sessions "
        "SET end_time = :endTime, cost = :cost, active = 0 "
        "WHERE id = :id AND active = 1"
        );

    updateQuery.bindValue(":endTime", endTime.toString(Qt::ISODateWithMs));
    updateQuery.bindValue(":cost", cost);
    updateQuery.bindValue(":id", sessionId);

    if (!updateQuery.exec() || updateQuery.numRowsAffected() == 0) {
        qDebug() << "Ошибка завершения сессии:"
                 << updateQuery.lastError().text();
        return false;
    }

    m_computerManager->updateComputerStatus(
        computerId, Computer::Status::Available
        );

    return true;
}

bool SessionManager::updateSessionCost(int sessionId)
{
    if (!m_databaseManager || !m_rateManager)
        return false;

    QSqlQuery query(m_databaseManager->getDatabase());

    query.prepare(
        "SELECT rate_id, start_time "
        "FROM sessions "
        "WHERE id = :id AND active = 1"
        );

    query.bindValue(":id", sessionId);

    if (!query.exec() || !query.next())
        return false;

    int rateId = query.value("rate_id").toInt();

    QDateTime startTime = QDateTime::fromString(
        query.value("start_time").toString(),
        Qt::ISODateWithMs
        );

    if (!startTime.isValid()) {
        startTime = QDateTime::fromString(
            query.value("start_time").toString(),
            Qt::ISODate
            );
    }

    Rate *rate = m_rateManager->findRateById(rateId);

    if (!rate || !startTime.isValid()) {
        delete rate;
        return false;
    }

    double hours = startTime.msecsTo(QDateTime::currentDateTime())
                   / 3600000.0;

    double cost = rate->getHourlyPrice() * hours;

    delete rate;

    QSqlQuery updateQuery(m_databaseManager->getDatabase());

    updateQuery.prepare(
        "UPDATE sessions SET cost = :cost "
        "WHERE id = :id AND active = 1"
        );

    updateQuery.bindValue(":cost", cost);
    updateQuery.bindValue(":id", sessionId);

    return updateQuery.exec();
}

Session *SessionManager::findSessionById(int sessionId)
{
    if (!m_databaseManager)
        return nullptr;

    QSqlQuery query(m_databaseManager->getDatabase());

    query.prepare(
        "SELECT id, user_id, computer_id, rate_id, start_time, cost "
        "FROM sessions WHERE id = :id"
        );

    query.bindValue(":id", sessionId);

    if (!query.exec() || !query.next())
        return nullptr;

    QDateTime startTime = QDateTime::fromString(
        query.value("start_time").toString(),
        Qt::ISODateWithMs
        );

    if (!startTime.isValid()) {
        startTime = QDateTime::fromString(
            query.value("start_time").toString(),
            Qt::ISODate
            );
    }

    Session *session = new Session(
        query.value("id").toInt(),
        query.value("user_id").toInt(),
        query.value("computer_id").toInt(),
        query.value("rate_id").toInt(),
        startTime
        );

    session->setCost(query.value("cost").toDouble());

    return session;
}

QVector<Session> SessionManager::getActiveSessions()
{
    QVector<Session> sessions;

    if (!m_databaseManager)
        return sessions;

    QSqlQuery query(m_databaseManager->getDatabase());

    if (!query.exec(
            "SELECT id, user_id, computer_id, rate_id, start_time, cost "
            "FROM sessions WHERE active = 1")) {
        return sessions;
    }

    while (query.next()) {
        QDateTime startTime = QDateTime::fromString(
            query.value("start_time").toString(),
            Qt::ISODateWithMs
            );

        if (!startTime.isValid()) {
            startTime = QDateTime::fromString(
                query.value("start_time").toString(),
                Qt::ISODate
                );
        }

        Session session(
            query.value("id").toInt(),
            query.value("user_id").toInt(),
            query.value("computer_id").toInt(),
            query.value("rate_id").toInt(),
            startTime
            );

        session.setCost(query.value("cost").toDouble());
        sessions.append(session);
    }

    return sessions;
}

QVector<Session> SessionManager::getAllSessions()
{
    QVector<Session> sessions;

    if (!m_databaseManager)
        return sessions;

    QSqlQuery query(m_databaseManager->getDatabase());

    if (!query.exec(
            "SELECT id, user_id, computer_id, rate_id, start_time, cost "
            "FROM sessions ORDER BY id")) {
        return sessions;
    }

    while (query.next()) {
        QDateTime startTime = QDateTime::fromString(
            query.value("start_time").toString(),
            Qt::ISODateWithMs
            );

        if (!startTime.isValid()) {
            startTime = QDateTime::fromString(
                query.value("start_time").toString(),
                Qt::ISODate
                );
        }

        Session session(
            query.value("id").toInt(),
            query.value("user_id").toInt(),
            query.value("computer_id").toInt(),
            query.value("rate_id").toInt(),
            startTime
            );

        session.setCost(query.value("cost").toDouble());
        sessions.append(session);
    }

    return sessions;
}
