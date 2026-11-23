
#ifndef ROOMLIST_H
#define ROOMLIST_H

#include <iostream>
#include <string>

using namespace std;

class Room {
public:
    int roomId;
    string roomName;
    int capacity;
    int occupied_count;
    int* seat_occupants;

    Room() {
        roomId = 0;
        roomName = "";
        capacity = 0;
       occupied_count = 0;
        seat_occupants = nullptr;
    }
};

class RoomNode {
public:
    Room* roomData;
    RoomNode* next;

    RoomNode() {
        roomData = nullptr;
        next = nullptr;
    }
};

class RoomList {
private:
    RoomNode* head;
    int count;

public:
    RoomList() {
        head = nullptr;
        count = 0;
    }

    bool isEmpty() const {
        return head == nullptr;
    }

    int size() const {
        return count;
    }

    Room* searchRoom(int roomId) const;
    bool insertRoom(int roomId, const string& roomName, int capacity);
    bool deleteRoom(int roomId);
    bool assignFirstAvailableSeat(int studentId, int& outRoomId, int& outSeatNumber);
    bool freeSeat(int roomId, int seatNumber);
    void displayRooms() const;
    void clearAll();
};

#endif