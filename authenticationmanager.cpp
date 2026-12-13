
#include "authenticationmanager.h"

AuthenticationManager::AuthenticationManager(UserManager *userManager)
    : m_userManager(userManager)
{
}

User *AuthenticationManager::login(
    const QString &email,
    const QString &password)
{
    if (!m_userManager ||
        email.trimmed().isEmpty() ||
        password.isEmpty()) {
        return nullptr;
    }

    return m_userManager->authenticate(email.trimmed(), password);
}

bool AuthenticationManager::registerUser(
    const QString &name,
    const QString &email,
    const QString &password)
{
    if (!m_userManager ||
        name.trimmed().isEmpty() ||
        email.trimmed().isEmpty() ||
        password.isEmpty()) {
        return false;
    }

    User user(
        0,
        name.trimmed(),
        email.trimmed(),
        password,
        User::Role::Client
        );

    return m_userManager->registerUser(user);
}
