#ifndef _BOOKING_H
#define _BOOKING_H

#include "account.h"
#include "room.h"

typedef struct {
    int bookingID;
    char username[21]; 
    int roomID;
    int nights;
    float totalCost;
} Booking;


int createBooking(Booking *bookings, int *bookingCount, int maxBooking,  Room *rooms, int roomCount, struct Account *users, int accountCount, char *username,  int roomID, int nights);
int cancelBooking(Booking *bookings, int *bookingCount, int bookingID, Room *rooms, int roomCount, struct Account *users, int accountCount, char *username);
void printUserBookings(Booking *bookings, int bookingCount, char *username);
float calculateTotalCost(float price, int nights);

#endif