#include <iostream>
using namespace std;

struct Room
{
    int roomNumber;
    int capacity;
    int availableSeats;
    bool* seatOccupied; // TRUE FULL ,FALSE EMPTY
    Room* next;
};

Room* roomHead = NULL;

void insertRoom(int number, int capacity)
{
    Room* roomPtr = roomHead;

    while (roomPtr != NULL)
    {
        if (roomPtr->roomNumber == number)
        {
            cout << "This room number already Opend.\n";
            return;
        }
        roomPtr = roomPtr->next;
    }


    Room* newRoomPtr = new Room;
    newRoomPtr->roomNumber = number;
    newRoomPtr->capacity = capacity; //=(*newRoomPtr).capacity
    newRoomPtr->availableSeats = capacity; //no occupied seats at beg
    newRoomPtr->seatOccupied = new bool[capacity];

    for (int i = 0; i < capacity; i++)
    {
        newRoomPtr->seatOccupied[i] = false;
    }

    newRoomPtr->next = NULL;

    if (roomHead == NULL)
    {
        roomHead = newRoomPtr;
    }
    else
    {
        roomPtr = roomHead;

        while (roomPtr->next != NULL)
        {
            roomPtr = roomPtr->next;
        }

        roomPtr->next = newRoomPtr;
    }

    cout << "Room added successfully.\n";
}

Room* searchRoom(int number)
{
    Room* roomPtr = roomHead;

    while (roomPtr != NULL)
    {
        if (roomPtr->roomNumber == number)
        {
            return roomPtr;
        }

        roomPtr = roomPtr->next;
    }

    return NULL;
}

bool deleteRoom(int number)
{
    if (roomHead == NULL)
    {
        cout << "Room list is empty.\n";
        return false;
    }

    Room* roomPtr = roomHead;
    Room* previousPtr = NULL;

    while (roomPtr != NULL && roomPtr->roomNumber != number)
    {
        previousPtr = roomPtr;
        roomPtr = roomPtr->next;
    }

    if (roomPtr == NULL)
    {
        cout << "Room was not found.\n";
        return false;
    }

    if (roomPtr->availableSeats != roomPtr->capacity)
    {
        cout << "Cannot delete a room that has allocated seats.\n";
        return false;
    }

    if (previousPtr == NULL)
    {
        roomHead = roomPtr->next;
    }
    else
    {
        previousPtr->next = roomPtr->next;
    }

    delete[] roomPtr->seatOccupied;
    delete roomPtr;
    cout << "Room deleted successfully.\n";
    return true;
}

Room* findAvailableRoom()
{
    Room* roomPtr = roomHead;

    while (roomPtr != NULL)
    {
        if (roomPtr->availableSeats > 0)
        {
            return roomPtr;
        }

        roomPtr = roomPtr->next;
    }

    return NULL;
}

void displayRooms()
{
    if (roomHead == NULL)
    {
        cout << "Room list is empty.\n";
        return;
    }

    Room* roomPtr = roomHead;

    cout << "\nRoom details:\n";
    while (roomPtr != NULL)
    {
        cout << "Room "<< roomPtr->roomNumber
             << " \n Capacity: " << roomPtr->capacity
             << " \n Available seats: " << roomPtr->availableSeats << endl;

        roomPtr = roomPtr->next;
    }
}
