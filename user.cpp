
#include "user.h"

User::User()
    : m_id(0),
    m_role(Role::Client)
{
}

User::User(int id,
           const QString &name,
           const QString &email,
           const QString &password,
           Role role)
    : m_id(id),
    m_name(name),
    m_email(email),
    m_password(password),
    m_role(role)
{
}

int User::getId() const
{
    return m_id;
}

QString User::getName() const
{
    return m_name;
}

QString User::getEmail() const
{
    return m_email;
}

QString User::getPassword() const
{
    return m_password;
}

User::Role User::getRole() const
{
    return m_role;
}

void User::setName(const QString &name)
{
    m_name = name;
}

void User::setEmail(const QString &email)
{
    m_email = email;
}

void User::setPassword(const QString &password)
{
    m_password = password;
}

void User::setRole(Role role)
{
    m_role = role;
}

bool User::isAdmin() const
{
    return m_role == Role::Admin;
}
