#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "room.h"
#include "account.h"
#include "booking.h"
#include "admin.h"
#include "room.c"
#include "account.c"
#include "booking.c"
#include "admin.c"

extern int CURRENT_USER_ID;   // used in booking.c

void printAvailableRooms(Room *rooms);

int main() {

    Room *rooms = loadRooms("rooms.txt");
    Account *accounts = loadAccounts("accounts.txt");
    Booking *bookings = loadBookings("bookings.txt");

    Account *currentUser = NULL;
    int choice;

    printf("=== Hotel Management System ===\n");

    do {
        printf("\n=== Main Menu ===\n");
        printf("1. Register\n");
        printf("2. Login\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {

        // ----------------------------------------------------
        // REGISTER
        // ----------------------------------------------------
        case 1: {
            char username[20], password[20];
            int age, valid;

            valid = 0;
            do {
                printf("Username (max 19 chars): ");
                scanf(" %[^\n]", username);
                if (strlen(username) > 19)
                    printf("Error: too long, try again.\n");
                else
                    valid = 1;
            } while (!valid);

            printf("Age: ");
            scanf("%d", &age);

            valid = 0;
            do {
                printf("Password (max 19 chars): ");
                scanf("%s", password);
                if (strlen(password) > 19)
                    printf("Error: too long, try again.\n");
                else
                    valid = 1;
            } while (!valid);

            accounts = registerAccount(accounts, username, age, password);
            break;
        }

        // ----------------------------------------------------
        // LOGIN
        // ----------------------------------------------------
        case 2: {
            char username[20], password[20];
            int valid = 0;

            do {
                printf("Username (max 19 chars): ");
                scanf("%s", username);
                if (strlen(username) > 19)
                    printf("Error: too long, try again.\n");
                else
                    valid = 1;
            } while (!valid);

            valid = 0;
            do {
                printf("Password (max 19 chars): ");
                scanf("%s", password);
                if (strlen(password) > 19)
                    printf("Error: too long, try again.\n");
                else
                    valid = 1;
            } while (!valid);

            currentUser = login(accounts, username, password);

            if (currentUser == NULL) {
                printf("Login failed! Invalid credentials.\n");
                break;
            }

            // store current user ID globally for cancelBooking
            CURRENT_USER_ID = currentUser->accountID;

            // ------------------------------------------------
            // ADMIN MENU
            // ------------------------------------------------
            if (currentUser->isAdmin == 1) {
                adminMenu(&rooms, &accounts, &bookings);
                break;
            }

            // ------------------------------------------------
            // USER MENU
            // ------------------------------------------------
            int userChoice = 0;
            while (userChoice != 5) {

                printf("\n=== User Menu ===\n");
                printf("1. View Available Rooms\n");
                printf("2. Book a Room\n");
                printf("3. Cancel a Booking\n");
                printf("4. View My Bookings\n");
                printf("5. Logout\n");
                printf("Enter your choice: ");
                scanf("%d", &userChoice);

                switch(userChoice) {

                case 1:
                    printAvailableRooms(rooms);
                    break;

                case 2: {
                    int roomID, nights;
                    printf("Enter Room ID: ");
                    scanf("%d", &roomID);
                    printf("Enter number of nights: ");
                    scanf("%d", &nights);

                    bookings = createBooking(bookings, rooms,
                                             currentUser->accountID,
                                             roomID, nights);
                    break;
                }

                case 3: {
                    int bookingID;
                    printf("Enter Booking ID: ");
                    scanf("%d", &bookingID);

                    bookings = cancelBooking(bookings, bookingID, rooms);
                    break;
                }

                case 4:
                    printUserBookings(bookings, currentUser->accountID);
                    break;

                case 5:
                    printf("Logged out.\n");
                    break;

                default:
                    printf("Invalid choice!\n");
                }
            }

            break;
        }

        // ----------------------------------------------------
        // EXIT
        // ----------------------------------------------------
        case 3:
            printf("Saving data and exiting...\n");
            saveRooms(rooms, "rooms.txt");
            saveAccounts(accounts, "accounts.txt");
            saveBookings(bookings, "bookings.txt");

            freeRooms(rooms);
            freeAccounts(accounts);
            freeBookings(bookings);
            break;

        default:
            printf("Invalid choice!\n");
        }

    } while (choice != 3);

    return 0;
}


// ------------------------------------------------------------
// PRINT AVAILABLE ROOMS
// ------------------------------------------------------------
void printAvailableRooms(Room *rooms) {

    printf("\n%-5s %-10s %-5s %-10s %-7s %s\n",
           "ID", "Type", "Cap", "Price", "Status", "Amenities");
    printf("------------------------------------------------------------\n");

    Room *p = rooms;

    while (p != NULL) {

        if (p->status == 'A') {

            const char *typeStr;
            switch (p->roomType) {
                case STANDARD: typeStr = "STANDARD"; break;
                case DELUXE:   typeStr = "DELUXE";   break;
                case SUITE:    typeStr = "SUITE";    break;
                default:       typeStr = "UNKNOWN";  break;
            }

            printf("%-5d %-10s %-5d %-10.2f %-7c ",
                   p->roomID, typeStr, p->capacity,
                   p->price, p->status);

            for (int i = 0; i < p->amenityCount; i++) {
                printf("%s", p->amenities[i]);
                if (i < p->amenityCount - 1)
                    printf(", ");
            }

            printf("\n");
        }

        p = p->next;
    }
}
