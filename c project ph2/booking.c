#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "booking.h"
#include "room.h"

int CURRENT_USER_ID = -1;   // GLOBAL: stores the ID of the logged-in user

float calculateTotalCost(float price, int nights) {
    return price * nights;
}

Booking* loadBookings(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) return NULL;

    Booking *head = NULL, *tail = NULL;

    int id, roomID, accountID, nights;
    float total;

    while (fscanf(fp, "%d %d %d %d %f",
                  &id, &roomID, &accountID, &nights, &total) == 5) {

        Booking *b = malloc(sizeof(Booking));
        b->bookingID = id;
        b->roomID = roomID;
        b->accountID = accountID;
        b->nights = nights;
        b->totalCost = total;
        b->next = NULL;

        if (head == NULL) {
            head = b;
            tail = b;
        } else {
            tail->next = b;
            tail = b;
        }
    }

    fclose(fp);
    return head;
}

void saveBookings(Booking *head, const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (!fp) return;

    Booking *cur = head;
    while (cur != NULL) {
        fprintf(fp, "%d %d %d %d %.2f\n",
                cur->bookingID,
                cur->roomID,
                cur->accountID,
                cur->nights,
                cur->totalCost);
        cur = cur->next;
    }

    fclose(fp);
}

Booking* createBooking(Booking *head, Room *rooms,
                       int accountID, int roomID, int nights) {

    Room *r = findRoom(rooms, roomID);
    if (r == NULL) {
        printf("Room not found.\n");
        return head;
    }
    if (r->status == 'O') {
        printf("Room is already occupied.\n");
        return head;
    }

    Booking *newB = malloc(sizeof(Booking));
    newB->bookingID = 1;

    Booking *cur = head;
    while (cur != NULL) {
        if (cur->bookingID >= newB->bookingID)
            newB->bookingID = cur->bookingID + 1;
        cur = cur->next;
    }

    newB->roomID = roomID;
    newB->accountID = accountID;
    newB->nights = nights;
    newB->totalCost = calculateTotalCost(r->price, nights);
    newB->next = NULL;

    r->status = 'O';

    if (head == NULL) return newB;

    cur = head;
    while (cur->next != NULL)
        cur = cur->next;
    cur->next = newB;

    printf("Booking created successfully! ID: %d\n", newB->bookingID);
    return head;
}

Booking* cancelBooking(Booking *head, int bookingID, Room *rooms) {
    Booking *cur = head;
    Booking *prev = NULL;

    while (cur != NULL) {

        if (cur->bookingID == bookingID) {

                       if (cur->accountID != CURRENT_USER_ID) {
                printf("Error: You cannot cancel another user's booking.\n");
                return head;
            }

            Room *r = findRoom(rooms, cur->roomID);
            if (r != NULL)
                r->status = 'A';

            if (prev == NULL) {
                Booking *temp = cur->next;
                free(cur);
                printf("Booking %d cancelled successfully.\n", bookingID);
                return temp;
            }

            prev->next = cur->next;
            free(cur);
            printf("Booking %d cancelled successfully.\n", bookingID);
            return head;
        }

        prev = cur;
        cur = cur->next;
    }

    printf("Booking not found.\n");
    return head;
}

void printUserBookings(Booking *head, int accountID) {
    Booking *cur = head;
    int found = 0;

    while (cur != NULL) {
        if (cur->accountID == accountID) {
            printf("Booking ID: %d | Room %d | Nights: %d | Total: %.2f\n",
                   cur->bookingID,
                   cur->roomID,
                   cur->nights,
                   cur->totalCost);
            found = 1;
        }
        cur = cur->next;
    }

    if (!found)
        printf("You have no bookings.\n");
}

void freeBookings(Booking *head) {
    Booking *cur = head;
    while (cur != NULL) {
        Booking *next = cur->next;
        free(cur);
        cur = next;
    }
}
