#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "room.h"

Room* loadRooms(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Cannot open rooms file.\n");
        return NULL;
    }

    Room *head = NULL;
    int typeInt;
    Room newRoom;

    // roomID typeInt capacity price status amenityCount
    while (fscanf(file, "%d %d %d %f %c %d",
                  &newRoom.roomID,
                  &typeInt,
                  &newRoom.capacity,
                  &newRoom.price,
                  &newRoom.status,
                  &newRoom.amenityCount) == 6) {

        // Map int to enum RoomType
        switch (typeInt) {
            case 0: newRoom.roomType = STANDARD; break;
            case 1: newRoom.roomType = DELUXE;   break;
            case 2: newRoom.roomType = SUITE;    break;
            default: newRoom.roomType = STANDARD; break;
        }

        // Clamp amenityCount to max = 5
        if (newRoom.amenityCount > 5)
            newRoom.amenityCount = 5;
        if (newRoom.amenityCount < 0)
            newRoom.amenityCount = 0;

        // Read amenities (one per line)
        for (int i = 0; i < newRoom.amenityCount; i++) {
            fscanf(file, " %[^\n]", newRoom.amenities[i]);
        }

        newRoom.next = NULL;
        addRoom(&head, newRoom);
    }

    fclose(file);
    return head;
}

void saveRooms(Room *head, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error saving rooms!\n");
        return;
    }

    Room *current = head;
    while (current != NULL) {
        // Write header line for each room
        fprintf(file, "%d %d %d %.2f %c %d\n",
                current->roomID,
                current->roomType,
                current->capacity,
                current->price,
                current->status,
                current->amenityCount);

        // Write amenities (one per line)
        for (int i = 0; i < current->amenityCount; i++) {
            fprintf(file, "%s\n", current->amenities[i]);
        }

        current = current->next;
    }

    fclose(file);
}

void printRooms(Room *head) {
    printf("\n%-5s %-10s %-5s %-10s %-7s %s\n",
           "ID", "Type", "Cap", "Price", "Status", "Amenities");
    printf("------------------------------------------------------------\n");

    Room *current = head;

    while (current != NULL) {

        const char *typeStr;
        switch (current->roomType) {
            case STANDARD: typeStr = "STANDARD"; break;
            case DELUXE:   typeStr = "DELUXE";   break;
            case SUITE:    typeStr = "SUITE";    break;
            default:       typeStr = "UNKNOWN";  break;
        }

        printf("%-5d %-10s %-5d %-10.2f %-7c ",
               current->roomID,
               typeStr,
               current->capacity,
               current->price,
               current->status);

        for (int j = 0; j < current->amenityCount; j++) {
            printf("%s", current->amenities[j]);
            if (j < current->amenityCount - 1) {
                printf(", ");
            }
        }
        printf("\n");

        current = current->next;
    }
}

Room* findRoom(Room *head, int roomID) {
    Room *current = head;
    while (current != NULL) {
        if (current->roomID == roomID) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

void searchRoomByType(Room *head, RoomType type) {
    printf("\n%-5s %-10s %-5s %-10s %-7s %s\n",
           "ID", "Type", "Cap", "Price", "Status", "Amenities");
    printf("------------------------------------------------------------\n");

    Room *current = head;

    while (current != NULL) {
        if (current->roomType == type) {

            const char *typeStr;
            switch (current->roomType) {
                case STANDARD: typeStr = "STANDARD"; break;
                case DELUXE:   typeStr = "DELUXE";   break;
                case SUITE:    typeStr = "SUITE";    break;
                default:       typeStr = "UNKNOWN";  break;
            }

            printf("%-5d %-10s %-5d %-10.2f %-7c ",
                   current->roomID,
                   typeStr,
                   current->capacity,
                   current->price,
                   current->status);

            for (int j = 0; j < current->amenityCount; j++) {
                printf("%s", current->amenities[j]);
                if (j < current->amenityCount - 1) {
                    printf(", ");
                }
            }
            printf("\n");
        }

        current = current->next;
    }
}

void updateRoomStatus(Room *head, int roomID, char newStatus) {
    Room *room = findRoom(head, roomID);
    if (room != NULL) {
        room->status = newStatus;
    } else {
        printf("This room is not found.\n");
    }
}

void addRoom(Room **head, Room newRoom) {
    Room *temp = (Room *)malloc(sizeof(Room));
    if (temp == NULL) {
        printf("Memory allocation failed for room.\n");
        return;
    }

    *temp = newRoom;
    temp->next = NULL;

    if (*head == NULL) {
        *head = temp;
    } else {
        Room *current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = temp;
    }
}

void freeRooms(Room *head) {
    while (head != NULL) {
        Room *temp = head;
        head = head->next;
        free(temp);
    }
}
