
#ifndef RATECALCULATOR_H
#define RATECALCULATOR_H

#include "ratestrategy.h"

#include <memory>

class RateCalculator
{
public:
    RateCalculator();

    void setStrategy(std::shared_ptr<RateStrategy> strategy);

    double calculate(double hourlyPrice,
                     double durationHours) const;

    QString getStrategyName() const;

private:
    std::shared_ptr<RateStrategy> m_strategy;
};

#endif // RATECALCULATOR_H
