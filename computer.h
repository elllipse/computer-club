
#ifndef COMPUTER_H
#define COMPUTER_H

#include <QString>

class Computer
{
public:
    enum class Status
    {
        Available,
        Occupied,
        OutOfOrder
    };

    Computer();
    Computer(int id,
             const QString &name,
             const QString &specifications,
             Status status);

    int getId() const;
    QString getName() const;
    QString getSpecifications() const;
    Status getStatus() const;

    void setName(const QString &name);
    void setSpecifications(const QString &specifications);
    void setStatus(Status status);

    bool isAvailable() const;

private:
    int m_id;
    QString m_name;
    QString m_specifications;
    Status m_status;
};

#endif // COMPUTER_H
