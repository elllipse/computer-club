
#ifndef NIGHTRATESTRATEGY_H
#define NIGHTRATESTRATEGY_H

#include "ratestrategy.h"

class NightRateStrategy : public RateStrategy
{
public:
    double calculate(double hourlyPrice,
                     double durationHours) const override;

    QString getName() const override;
};

#endif // NIGHTRATESTRATEGY_H
