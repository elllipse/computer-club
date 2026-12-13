
#ifndef COMPUTERMANAGER_H
#define COMPUTERMANAGER_H

#include "computer.h"
#include "databasemanager.h"

#include <QVector>

class ComputerManager
{
public:
    explicit ComputerManager(DatabaseManager *databaseManager);

    bool addComputer(const Computer &computer);
    bool removeComputer(int computerId);

    bool updateComputer(const Computer &computer);
    bool updateComputerStatus(int computerId,
                              Computer::Status status);

    Computer *findComputerById(int computerId);
    QVector<Computer> getAllComputers();

private:
    DatabaseManager *m_databaseManager;
};

#endif // COMPUTERMANAGER_H
