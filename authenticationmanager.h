
#ifndef AUTHENTICATIONMANAGER_H
#define AUTHENTICATIONMANAGER_H

#include "usermanager.h"

class AuthenticationManager
{
public:
    explicit AuthenticationManager(UserManager *userManager);

    User *login(const QString &email, const QString &password);

    bool registerUser(const QString &name,
                      const QString &email,
                      const QString &password);

private:
    UserManager *m_userManager;
};

#endif // AUTHENTICATIONMANAGER_H
