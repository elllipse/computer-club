
#include "standardratestrategy.h"

double StandardRateStrategy::calculate(
    double hourlyPrice,
    double durationHours) const
{
    if (hourlyPrice < 0.0 || durationHours <= 0.0)
        return 0.0;

    return hourlyPrice * durationHours;
}

QString StandardRateStrategy::getName() const
{
    return "Стандартный тариф";
}
