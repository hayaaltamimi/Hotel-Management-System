#ifndef BOOKING_H
#define BOOKING_H

#include "room.h"
#include "account.h"

typedef struct Booking {
    int bookingID;
    int roomID;
    int accountID;
    int nights;
    float totalCost;
    struct Booking *next;
} Booking;

// Function prototypes
Booking* loadBookings(const char *filename);
void saveBookings(Booking *head, const char *filename);
Booking* createBooking(Booking *head, Room *rooms, int accountID, int roomID, int nights);
Booking* cancelBooking(Booking *head, int bookingID, Room *rooms);
void printUserBookings(Booking *head, int accountID);
float calculateTotalCost(float pricePerNight, int nights);
void freeBookings(Booking *head);

#endif