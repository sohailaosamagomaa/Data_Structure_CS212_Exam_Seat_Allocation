
#include <iostream>
#include <string>

using namespace std;

class ExamRoom {
public:
    int roomId;          
    string hallName;
    int capacity;
    int occupied;
    ExamRoom* next;
};

class ExamRoomList {
private:
    ExamRoom* head;
    int count;
public:
    ExamRoomList();

    ~ExamRoomList();                    

    bool insertRoom(int id, string name, int cap);
    
    
    bool deleteRoom(int id);
    
    
    ExamRoom* searchRoom(int id);
    
    
    void display();
    
    
    void traverse();
    
    
    void sortByCapacity();                 
    
    
    bool updateRoom(int id, string name, int cap);
    
    
    bool isEmpty();
    
    
    int size();
};
