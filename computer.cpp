
#include "computer.h"

Computer::Computer()
    : m_id(0),
    m_status(Status::Available)
{
}

Computer::Computer(int id,
                   const QString &name,
                   const QString &specifications,
                   Status status)
    : m_id(id),
    m_name(name),
    m_specifications(specifications),
    m_status(status)
{
}

int Computer::getId() const
{
    return m_id;
}

QString Computer::getName() const
{
    return m_name;
}

QString Computer::getSpecifications() const
{
    return m_specifications;
}

Computer::Status Computer::getStatus() const
{
    return m_status;
}

void Computer::setName(const QString &name)
{
    m_name = name;
}

void Computer::setSpecifications(const QString &specifications)
{
    m_specifications = specifications;
}

void Computer::setStatus(Status status)
{
    m_status = status;
}

bool Computer::isAvailable() const
{
    return m_status == Status::Available;
}
