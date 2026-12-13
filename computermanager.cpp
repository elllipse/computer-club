
#include "computermanager.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QDebug>

ComputerManager::ComputerManager(DatabaseManager *databaseManager)
    : m_databaseManager(databaseManager)
{
}

bool ComputerManager::addComputer(const Computer &computer)
{
    if (!m_databaseManager ||
        !m_databaseManager->getDatabase().isOpen() ||
        computer.getName().trimmed().isEmpty()) {
        return false;
    }

    QSqlQuery query(m_databaseManager->getDatabase());

    query.prepare(
        "INSERT INTO computers (name, specifications, status) "
        "VALUES (:name, :specifications, :status)");

    query.bindValue(":name", computer.getName().trimmed());
    query.bindValue(":specifications",
                    computer.getSpecifications());
    query.bindValue(":status",
                    static_cast<int>(computer.getStatus()));

    if (!query.exec()) {
        qDebug() << query.lastError().text();
        return false;
    }

    return true;
}

bool ComputerManager::removeComputer(int computerId)
{
    if (!m_databaseManager ||
        !m_databaseManager->getDatabase().isOpen()) {
        return false;
    }

    QSqlQuery checkQuery(m_databaseManager->getDatabase());

    checkQuery.prepare(
        "SELECT COUNT(*) FROM bookings WHERE computer_id = :id");

    checkQuery.bindValue(":id", computerId);

    if (!checkQuery.exec() || !checkQuery.next()) {
        qDebug() << checkQuery.lastError().text();
        return false;
    }

    if (checkQuery.value(0).toInt() > 0)
        return false;

    QSqlQuery query(m_databaseManager->getDatabase());

    query.prepare("DELETE FROM computers WHERE id = :id");
    query.bindValue(":id", computerId);

    if (!query.exec()) {
        qDebug() << query.lastError().text();
        return false;
    }

    return query.numRowsAffected() > 0;
}

bool ComputerManager::updateComputer(const Computer &computer)
{
    if (!m_databaseManager ||
        !m_databaseManager->getDatabase().isOpen() ||
        computer.getId() <= 0 ||
        computer.getName().trimmed().isEmpty()) {
        return false;
    }

    QSqlQuery query(m_databaseManager->getDatabase());

    query.prepare(
        "UPDATE computers "
        "SET name = :name, "
        "specifications = :specifications, "
        "status = :status "
        "WHERE id = :id");

    query.bindValue(":name", computer.getName().trimmed());
    query.bindValue(":specifications",
                    computer.getSpecifications());
    query.bindValue(":status",
                    static_cast<int>(computer.getStatus()));
    query.bindValue(":id", computer.getId());

    if (!query.exec()) {
        qDebug() << query.lastError().text();
        return false;
    }

    return query.numRowsAffected() > 0;
}

bool ComputerManager::updateComputerStatus(
    int computerId,
    Computer::Status status)
{
    if (!m_databaseManager ||
        !m_databaseManager->getDatabase().isOpen()) {
        return false;
    }

    QSqlQuery query(m_databaseManager->getDatabase());

    query.prepare(
        "UPDATE computers SET status = :status WHERE id = :id");

    query.bindValue(":status", static_cast<int>(status));
    query.bindValue(":id", computerId);

    if (!query.exec()) {
        qDebug() << query.lastError().text();
        return false;
    }

    return query.numRowsAffected() > 0;
}

Computer *ComputerManager::findComputerById(int computerId)
{
    if (!m_databaseManager ||
        !m_databaseManager->getDatabase().isOpen()) {
        return nullptr;
    }

    QSqlQuery query(m_databaseManager->getDatabase());

    query.prepare(
        "SELECT id, name, specifications, status "
        "FROM computers WHERE id = :id");

    query.bindValue(":id", computerId);

    if (!query.exec() || !query.next())
        return nullptr;

    return new Computer(
        query.value("id").toInt(),
        query.value("name").toString(),
        query.value("specifications").toString(),
        static_cast<Computer::Status>(
            query.value("status").toInt())
        );
}

QVector<Computer> ComputerManager::getAllComputers()
{
    QVector<Computer> computers;

    if (!m_databaseManager ||
        !m_databaseManager->getDatabase().isOpen()) {
        return computers;
    }

    QSqlQuery query(m_databaseManager->getDatabase());

    if (!query.exec(
            "SELECT id, name, specifications, status FROM computers")) {
        qDebug() << query.lastError().text();
        return computers;
    }

    while (query.next()) {
        computers.append(Computer(
            query.value("id").toInt(),
            query.value("name").toString(),
            query.value("specifications").toString(),
            static_cast<Computer::Status>(
                query.value("status").toInt())
            ));
    }

    return computers;
}
