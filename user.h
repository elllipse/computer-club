
#ifndef USER_H
#define USER_H

#include <QString>

class User
{
public:
    enum class Role
    {
        Client,
        Admin
    };

    User();
    User(int id,
         const QString &name,
         const QString &email,
         const QString &password,
         Role role);

    int getId() const;
    QString getName() const;
    QString getEmail() const;
    QString getPassword() const;
    Role getRole() const;

    void setName(const QString &name);
    void setEmail(const QString &email);
    void setPassword(const QString &password);
    void setRole(Role role);

    bool isAdmin() const;

private:
    int m_id;
    QString m_name;
    QString m_email;
    QString m_password;
    Role m_role;
};

#endif // USER_H
