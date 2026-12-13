
#ifndef BOOKINGVALIDATOR_H
#define BOOKINGVALIDATOR_H

#include "booking.h"
#include "bookingmanager.h"
#include "computermanager.h"
#include "ratemanager.h"

class BookingValidator
{
public:
    BookingValidator(BookingManager *bookingManager,
                     ComputerManager *computerManager,
                     RateManager *rateManager);

    bool validate(const Booking &booking) const;

private:
    BookingManager *m_bookingManager;
    ComputerManager *m_computerManager;
    RateManager *m_rateManager;
};

#endif // BOOKINGVALIDATOR_H
