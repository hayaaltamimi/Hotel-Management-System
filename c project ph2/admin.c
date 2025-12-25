#include <stdio.h>
#include <stdlib.h>
#include "admin.h"

void viewAllRooms(Room *rooms) {
    Room *cur = rooms;
    while(cur != NULL) {
        printf("Room %d | Type %d | Cap %d | Price %.2f | %c\n",
               cur->roomID, cur->roomType, cur->capacity,
               cur->price, cur->status);
        cur = cur->next;
    }
}

void addNewRoom(Room **rooms) {
    Room newR;
    int typeInput;
    
    printf("Enter roomID: ");
    scanf("%d", &newR.roomID);
    
    // Check if room ID already exists
    Room *existingRoom = findRoom(*rooms, newR.roomID);
    if (existingRoom != NULL) {
        printf("Error: Room ID %d already exists!\n", newR.roomID);
        return;
    }
    
    // Validate room type
    do {
        printf("Enter type (0=STANDARD 1=DELUXE 2=SUITE): ");
        scanf("%d", &typeInput);
        
        if (typeInput < 0 || typeInput > 2) {
            printf("Invalid room type! Please enter 0, 1, or 2.\n");
        }
    } while (typeInput < 0 || typeInput > 2);
    
    newR.roomType = (RoomType)typeInput; 
    
    printf("Enter capacity: ");
    scanf("%d", &newR.capacity);
    printf("Enter price: ");
    scanf("%f", &newR.price);

    newR.status = 'A';
    newR.amenityCount = 0;

    addRoom(rooms, newR);
    printf("Room added successfully.\n");
}

void editRoom(Room *rooms, int roomID, float newPrice, int newCapacity) {
    Room *r = findRoom(rooms, roomID);
    if(r == NULL) {
        printf("Room not found.\n");
        return;
    }
    r->price = newPrice;
    r->capacity = newCapacity;
    printf("Room updated.\n");
}

void viewAllAccounts(Account *accounts) {
    Account *cur = accounts;
    while(cur != NULL) {
        printf("%d %s %d (Admin=%d)\n",
               cur->accountID, cur->username,
               cur->age, cur->isAdmin);
        cur = cur->next;
    }
}

void viewAllBookings(Booking *bookings, Account *accounts) {
    Booking *cur = bookings;
    while(cur != NULL) {
        printf("Booking %d | Room %d | User %d | Nights %d | Cost %.2f\n",
               cur->bookingID,
               cur->roomID,
               cur->accountID,
               cur->nights,
               cur->totalCost);
        cur = cur->next;
    }
}

void adminMenu(Room **rooms, Account **accounts, Booking **bookings) {
    int choice, id;
    float price;
    int cap;

    do {
        printf("\n--- Admin Menu ---\n");
        printf("1. View All Rooms\n");
        printf("2. Add New Room\n");
        printf("3. Edit Room\n");
        printf("4. View All Bookings\n");
        printf("5. View All Accounts\n");
        printf("6. Logout\n");

        scanf("%d", &choice);

        switch(choice) {
            case 1:
                viewAllRooms(*rooms);
                break;
            case 2:
                addNewRoom(rooms);
                break;
            case 3:
                printf("Enter Room ID: ");
                scanf("%d", &id);
                printf("New Price: ");
                scanf("%f", &price);
                printf("New Capacity: ");
                scanf("%d", &cap);
                editRoom(*rooms, id, price, cap);
                break;
            case 4:
                viewAllBookings(*bookings, *accounts);
                break;
            case 5:
                viewAllAccounts(*accounts);
                break;
        }

    } while(choice != 6);
}