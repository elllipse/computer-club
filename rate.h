
#ifndef RATE_H
#define RATE_H

#include <QString>

class Rate
{
public:
    Rate();

    Rate(int id,
         const QString &name,
         double hourlyPrice,
         const QString &description);

    int getId() const;
    QString getName() const;
    double getHourlyPrice() const;
    QString getDescription() const;

    void setName(const QString &name);
    void setHourlyPrice(double hourlyPrice);
    void setDescription(const QString &description);

    double calculateCost(double hours) const;

private:
    int m_id;
    QString m_name;
    double m_hourlyPrice;
    QString m_description;
};

#endif // RATE_H
