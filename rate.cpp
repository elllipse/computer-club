
#include "rate.h"

Rate::Rate()
    : m_id(0),
    m_hourlyPrice(0.0)
{
}

Rate::Rate(int id,
           const QString &name,
           double hourlyPrice,
           const QString &description)
    : m_id(id),
    m_name(name),
    m_hourlyPrice(hourlyPrice),
    m_description(description)
{
}

int Rate::getId() const
{
    return m_id;
}

QString Rate::getName() const
{
    return m_name;
}

double Rate::getHourlyPrice() const
{
    return m_hourlyPrice;
}

QString Rate::getDescription() const
{
    return m_description;
}

void Rate::setName(const QString &name)
{
    m_name = name;
}

void Rate::setHourlyPrice(double hourlyPrice)
{
    m_hourlyPrice = hourlyPrice;
}

void Rate::setDescription(const QString &description)
{
    m_description = description;
}

double Rate::calculateCost(double hours) const
{
    if (hours <= 0.0 || m_hourlyPrice < 0.0)
        return 0.0;

    return m_hourlyPrice * hours;
}
