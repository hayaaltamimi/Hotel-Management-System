#ifndef ROOM_H
#define ROOM_H

enum RoomType {
    STANDARD,
    DELUXE,
    SUITE
};

typedef struct {
    int roomID;    //unique room identifier
    enum RoomType roomType;
    int capacity;
    float price;
    char status;                // 'A' or 'O'
    char amenities[3][20];      // amenities for each room
    int amenityCount;
} Room;

void initRooms(Room* rooms);
void printRooms(Room* rooms, int roomCount);
Room* searchRoomByID(Room* rooms, int roomCount, int roomID);
void searchRoomByType(Room* rooms, int roomCount, enum RoomType type);
void updateRoomStatus(Room* rooms, int roomCount, int roomID, char status);

#endif