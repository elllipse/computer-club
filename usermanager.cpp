
#include "usermanager.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QDebug>

UserManager::UserManager(DatabaseManager *databaseManager)
    : m_databaseManager(databaseManager)
{
}

bool UserManager::registerUser(const User &user)
{
    if (!m_databaseManager ||
        !m_databaseManager->getDatabase().isOpen())
        return false;

    QSqlQuery query(m_databaseManager->getDatabase());

    query.prepare(
        "INSERT INTO users (name, email, password, role) "
        "VALUES (:name, :email, :password, :role)");

    query.bindValue(":name", user.getName());
    query.bindValue(":email", user.getEmail());
    query.bindValue(":password", user.getPassword());
    query.bindValue(":role",
                    static_cast<int>(user.getRole()));

    if (!query.exec()) {
        qDebug() << query.lastError().text();
        return false;
    }

    return true;
}

User *UserManager::authenticate(const QString &email,
                                const QString &password)
{
    if (!m_databaseManager ||
        !m_databaseManager->getDatabase().isOpen())
        return nullptr;

    QSqlQuery query(m_databaseManager->getDatabase());

    query.prepare(
        "SELECT id, name, email, password, role "
        "FROM users WHERE email = :email AND password = :password");

    query.bindValue(":email", email);
    query.bindValue(":password", password);

    if (!query.exec() || !query.next())
        return nullptr;

    return new User(
        query.value("id").toInt(),
        query.value("name").toString(),
        query.value("email").toString(),
        query.value("password").toString(),
        static_cast<User::Role>(query.value("role").toInt())
        );
}

User *UserManager::findUserById(int id)
{
    if (!m_databaseManager ||
        !m_databaseManager->getDatabase().isOpen())
        return nullptr;

    QSqlQuery query(m_databaseManager->getDatabase());

    query.prepare(
        "SELECT id, name, email, password, role "
        "FROM users WHERE id = :id");

    query.bindValue(":id", id);

    if (!query.exec() || !query.next())
        return nullptr;

    return new User(
        query.value("id").toInt(),
        query.value("name").toString(),
        query.value("email").toString(),
        query.value("password").toString(),
        static_cast<User::Role>(query.value("role").toInt())
        );
}

QVector<User> UserManager::getAllUsers()
{
    QVector<User> users;

    if (!m_databaseManager ||
        !m_databaseManager->getDatabase().isOpen())
        return users;

    QSqlQuery query(m_databaseManager->getDatabase());

    if (!query.exec(
            "SELECT id, name, email, password, role FROM users"))
        return users;

    while (query.next()) {
        users.append(User(
            query.value("id").toInt(),
            query.value("name").toString(),
            query.value("email").toString(),
            query.value("password").toString(),
            static_cast<User::Role>(query.value("role").toInt())
            ));
    }

    return users;
}
