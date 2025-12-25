#include <stdio.h>
#include <string.h>
#include "room.h"
#include "room.c"
#include "account.h"
#include "account.c"
#include "booking.h"
#include "booking.c"

#define ROOM_COUNT 3
#define MAX_ACCOUNTS 20
#define MAX_BOOKINGS 20

int main() {
    Room rooms[ROOM_COUNT];
    struct Account accounts[MAX_ACCOUNTS];
    Booking bookings[MAX_BOOKINGS];

    int roomCount = ROOM_COUNT;
    int accountCount = 0;
    int bookingCount = 0;

    initRooms(rooms);

    int choice, userChoice;
    char username[21], password[21];

    do {
        printf("\n=== Main Menu ===\n");
        printf("1. Register\n");
        printf("2. Login\n");
        printf("3. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                if (registerAccount(accounts, &accountCount, MAX_ACCOUNTS))
                    printf("Registered successfully!\n");
                else
                    printf("Registration failed.\n");
                break;

            case 2: {
                printf("Username: ");
                scanf("%20s", username);
                printf("Password: ");
                scanf("%20s", password);

                int userIndex = login(accounts, accountCount, username, password);
                if (userIndex == -1) {
                    printf("Login failed! Invalid credentials.\n");
                    break;
                }

                printf("Welcome %s!\n", accounts[userIndex].fullName);

                do {
                    printf("\n=== User Menu ===\n");
                    printf("1. View Rooms\n");
                    printf("2. Search by Type\n");
                    printf("3. Book Room\n");
                    printf("4. View My Bookings\n");
                    printf("5. Cancel Booking\n");
                    printf("6. Logout\n");
                    printf("Choice: ");
                    scanf("%d", &userChoice);

                    switch (userChoice) {
                        case 1:
                            printRooms(rooms, roomCount);
                            break;

                        case 2: {
                            int type;
                            printf("Enter type (0=STANDARD,1=DELUXE,2=SUITE): ");
                            scanf("%d", &type);
                            if (type >= 0 && type <= 2)
                                searchRoomByType(rooms, roomCount, (enum RoomType)type);
                            else
                                printf("Invalid type!\n");
                            break;
                        }

                        case 3: {
                            int roomID, nights;
                            printf("Enter Room ID to book: ");
                            scanf("%d", &roomID);
                            printf("Enter number of nights: ");
                            scanf("%d", &nights);

                            if (createBooking(bookings, &bookingCount, MAX_BOOKINGS,
                                              rooms, roomCount, accounts, accountCount,
                                              username, roomID, nights)) {
                               
                            }
                            break;
                        }

                        case 4:
                            printUserBookings(bookings, bookingCount, username);
                            break;

                        case 5: {
                            int bookingID;
                            printf("Enter Booking ID to cancel: ");
                            scanf("%d", &bookingID);
                            cancelBooking(bookings, &bookingCount, bookingID,
                                          rooms, roomCount, accounts, accountCount,
                                          username);
                            break;
                        }

                        case 6:
                            printf("Logged out.\n");
                            break;

                        default:
                            printf("Invalid choice!\n");
                    }
                } while (userChoice != 6);
                break;
            }

            case 3:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 3);

    return 0;
}
