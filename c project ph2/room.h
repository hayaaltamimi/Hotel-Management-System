#ifndef ROOM_H
#define ROOM_H

typedef enum {
    STANDARD,
    DELUXE,
    SUITE
} RoomType;

typedef struct Room {
    int roomID;              // unique room identifier
    RoomType roomType;       
    int capacity;
    float price;
    char status;            
    char amenities[5][20];   // amenities for each room (up to 5)
    int amenityCount;
    struct Room *next;       // pointer
} Room;

Room* loadRooms(const char *filename);


void saveRooms(Room *head, const char *filename);

 
void printRooms(Room *head);

Room* findRoom(Room *head, int roomID);

void searchRoomByType(Room *head, RoomType type);

void updateRoomStatus(Room *head, int roomID, char newStatus);

void addRoom(Room **head, Room newRoom);

void freeRooms(Room *head);

#endif
