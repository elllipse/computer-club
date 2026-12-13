
#ifndef RATEMANAGER_H
#define RATEMANAGER_H

#include "rate.h"
#include "databasemanager.h"

#include <QVector>

class RateManager
{
public:
    explicit RateManager(DatabaseManager *databaseManager);

    bool addRate(const Rate &rate);
    bool removeRate(int rateId);
    bool updateRate(const Rate &rate);

    Rate *findRateById(int rateId);
    QVector<Rate> getAllRates();

private:
    DatabaseManager *m_databaseManager;
};

#endif // RATEMANAGER_H
