
#include "ratecalculator.h"
#include "standardratestrategy.h"

RateCalculator::RateCalculator()
    : m_strategy(std::make_shared<StandardRateStrategy>())
{
}

void RateCalculator::setStrategy(
    std::shared_ptr<RateStrategy> strategy)
{
    if (strategy)
        m_strategy = strategy;
}

double RateCalculator::calculate(
    double hourlyPrice,
    double durationHours) const
{
    if (!m_strategy)
        return 0.0;

    return m_strategy->calculate(hourlyPrice, durationHours);
}

QString RateCalculator::getStrategyName() const
{
    if (!m_strategy)
        return QString();

    return m_strategy->getName();
}
