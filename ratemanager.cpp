
#include "ratemanager.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QDebug>

RateManager::RateManager(DatabaseManager *databaseManager)
    : m_databaseManager(databaseManager)
{
}

bool RateManager::addRate(const Rate &rate)
{
    if (!m_databaseManager ||
        !m_databaseManager->getDatabase().isOpen() ||
        rate.getName().trimmed().isEmpty() ||
        rate.getHourlyPrice() < 0.0) {
        return false;
    }

    QSqlQuery query(m_databaseManager->getDatabase());

    query.prepare(
        "INSERT INTO rates (name, hourly_price, description) "
        "VALUES (:name, :price, :description)");

    query.bindValue(":name", rate.getName().trimmed());
    query.bindValue(":price", rate.getHourlyPrice());
    query.bindValue(":description", rate.getDescription());

    if (!query.exec()) {
        qDebug() << query.lastError().text();
        return false;
    }

    return true;
}

bool RateManager::removeRate(int rateId)
{
    if (!m_databaseManager ||
        !m_databaseManager->getDatabase().isOpen()) {
        return false;
    }

    QSqlQuery checkQuery(m_databaseManager->getDatabase());

    checkQuery.prepare(
        "SELECT COUNT(*) FROM bookings WHERE rate_id = :id");

    checkQuery.bindValue(":id", rateId);

    if (!checkQuery.exec() || !checkQuery.next()) {
        qDebug() << checkQuery.lastError().text();
        return false;
    }

    if (checkQuery.value(0).toInt() > 0)
        return false;

    QSqlQuery query(m_databaseManager->getDatabase());

    query.prepare("DELETE FROM rates WHERE id = :id");
    query.bindValue(":id", rateId);

    if (!query.exec()) {
        qDebug() << query.lastError().text();
        return false;
    }

    return query.numRowsAffected() > 0;
}

bool RateManager::updateRate(const Rate &rate)
{
    if (!m_databaseManager ||
        !m_databaseManager->getDatabase().isOpen() ||
        rate.getId() <= 0 ||
        rate.getName().trimmed().isEmpty() ||
        rate.getHourlyPrice() < 0.0) {
        return false;
    }

    QSqlQuery query(m_databaseManager->getDatabase());

    query.prepare(
        "UPDATE rates "
        "SET name = :name, "
        "hourly_price = :price, "
        "description = :description "
        "WHERE id = :id");

    query.bindValue(":name", rate.getName().trimmed());
    query.bindValue(":price", rate.getHourlyPrice());
    query.bindValue(":description", rate.getDescription());
    query.bindValue(":id", rate.getId());

    if (!query.exec()) {
        qDebug() << query.lastError().text();
        return false;
    }

    return query.numRowsAffected() > 0;
}

Rate *RateManager::findRateById(int rateId)
{
    if (!m_databaseManager ||
        !m_databaseManager->getDatabase().isOpen()) {
        return nullptr;
    }

    QSqlQuery query(m_databaseManager->getDatabase());

    query.prepare(
        "SELECT id, name, hourly_price, description "
        "FROM rates WHERE id = :id");

    query.bindValue(":id", rateId);

    if (!query.exec() || !query.next())
        return nullptr;

    return new Rate(
        query.value("id").toInt(),
        query.value("name").toString(),
        query.value("hourly_price").toDouble(),
        query.value("description").toString()
        );
}

QVector<Rate> RateManager::getAllRates()
{
    QVector<Rate> rates;

    if (!m_databaseManager ||
        !m_databaseManager->getDatabase().isOpen()) {
        return rates;
    }

    QSqlQuery query(m_databaseManager->getDatabase());

    if (!query.exec(
            "SELECT id, name, hourly_price, description FROM rates")) {
        qDebug() << query.lastError().text();
        return rates;
    }

    while (query.next()) {
        rates.append(Rate(
            query.value("id").toInt(),
            query.value("name").toString(),
            query.value("hourly_price").toDouble(),
            query.value("description").toString()
            ));
    }

    return rates;
}
