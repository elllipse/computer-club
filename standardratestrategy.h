
#ifndef STANDARDRATESTRATEGY_H
#define STANDARDRATESTRATEGY_H

#include "ratestrategy.h"

class StandardRateStrategy : public RateStrategy
{
public:
    double calculate(double hourlyPrice,
                     double durationHours) const override;

    QString getName() const override;
};

#endif // STANDARDRATESTRATEGY_H
