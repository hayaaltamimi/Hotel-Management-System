#include <stdio.h>
#include <string.h>
#include "booking.h"
#include "room.h"
#include "account.h"

int createBooking(Booking *bookings, int *bookingCount, int maxBooking,
                  Room *rooms, int roomCount, struct Account *users,
                  int accountCount, char *username, int roomID, int nights) {
    // Check if the maximum number of bookings has been reached
    if (*bookingCount >= maxBooking) {
        printf("Booking limit reached.\n");
        return 0; 
    }

    // Check if the room is available
    Room *room = searchRoomByID(rooms, roomCount, roomID);
    if (room == NULL || room->status == 'O') {
        printf("Room is not available.\n");
        return 0;  
    }

    if (nights <= 0) { 
        printf("Invalid number of nights.\n"); 
        return 0;
    }  

    // Create the new booking
    Booking newBooking;
    newBooking.bookingID = *bookingCount + 1; 
    strcpy(newBooking.username, username);
    newBooking.roomID = roomID;
    newBooking.nights = nights;
    newBooking.totalCost = calculateTotalCost(room->price, nights);

    // Store the booking
    bookings[*bookingCount] = newBooking;
    (*bookingCount)++;

    // Update room status to 'O'
    updateRoomStatus(rooms, roomCount, roomID, 'O');

    // Find the user index and increment their booking count
    for (int i = 0; i < accountCount; i++) {
        if (strcmp(users[i].username, username) == 0) {
            users[i].bookingCount++;
            break;
        }
    }

    printf("Booking successful!\n");
    printf("Total cost: %.2f\n", newBooking.totalCost);
    return 1;
}

int cancelBooking(Booking *bookings, int *bookingCount, int bookingID,
                  Room *rooms, int roomCount, struct Account *users,
                  int accountCount, char *username) {
    int found = -1;
    int bookedRoomID;

    // Look for the booking that belongs to this user and has the same ID
    for (int i = 0; i < *bookingCount; i++) {
        if (bookings[i].bookingID == bookingID &&
            strcmp(bookings[i].username, username) == 0) {
            found = i;
            break;
        }
    }

    if (found == -1) {
        printf("Booking not found or not owned by this user.\n");
        return 0;
    }

    // Get the room ID from that booking
    bookedRoomID = bookings[found].roomID;

    // Make the room available again
    updateRoomStatus(rooms, roomCount, bookedRoomID, 'A');

    // Decrease the user’s booking count
    for (int i = 0; i < accountCount; i++) {
        if (strcmp(users[i].username, username) == 0) {
            if (users[i].bookingCount > 0)
                users[i].bookingCount -= 1;
            break;
        }
    }

    // Remove the booking
    for (int i = found; i < *bookingCount - 1; i++) {
        bookings[i] = bookings[i + 1];
    }

    (*bookingCount)--;

    printf("Booking cancelled successfully.\n");
    return 1;
}

void printUserBookings(Booking *bookings, int bookingCount, char *username) {
    int count = 0;
    for (int i = 0; i < bookingCount; i++) {
        if (strcmp(bookings[i].username, username) == 0) {
            count++;
            printf("Booking %d: Room %d, Nights %d, Cost %.2f\n",
                   bookings[i].bookingID,
                   bookings[i].roomID,
                   bookings[i].nights,
                   bookings[i].totalCost);
        }
    }

    if (count == 0) {
        printf("You have no bookings.\n");
    }
}

float calculateTotalCost(float price, int nights) {
    return price * nights;
}
