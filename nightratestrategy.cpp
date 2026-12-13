
#include "nightratestrategy.h"

double NightRateStrategy::calculate(
    double hourlyPrice,
    double durationHours) const
{
    if (hourlyPrice < 0.0 || durationHours <= 0.0)
        return 0.0;

    return hourlyPrice * durationHours * 0.8;
}

QString NightRateStrategy::getName() const
{
    return "Ночной тариф";
}
