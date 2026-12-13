
#ifndef RATESTRATEGY_H
#define RATESTRATEGY_H

#include <QString>

class RateStrategy
{
public:
    virtual ~RateStrategy();

    virtual double calculate(double hourlyPrice,
                             double durationHours) const = 0;

    virtual QString getName() const = 0;
};

#endif // RATESTRATEGY_H
