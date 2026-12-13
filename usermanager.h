
#ifndef USERMANAGER_H
#define USERMANAGER_H

#include "user.h"
#include "databasemanager.h"

#include <QVector>

class UserManager
{
public:
    explicit UserManager(DatabaseManager *databaseManager);

    bool registerUser(const User &user);
    User *authenticate(const QString &email,
                       const QString &password);

    User *findUserById(int id);
    QVector<User> getAllUsers();

private:
    DatabaseManager *m_databaseManager;
};

#endif // USERMANAGER_H
