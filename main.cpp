#include <iostream>
#include <string>

using namespace std;

struct Student 
{
    int id;
    string name;
    int roomNumber;
    int seatNumber;
    bool allocated; 
};

struct Room 
{
    int roomNumber;
    int seat_num;
    int availableSeats;
    bool* seatOccupied;// true = full  false = empty
    Room* next;
};

const int MAX_STUDENT = 100;
Student students [MAX_STUDENTS];
int studentCount = 0;

//stack functions
bool isEmptyStack();
int stackSize();
void pushHistory();
void popHistory();
void displayHistory();

//Queue functions
bool isEmptyQueue();
int sizeQueue();
int frontQueue();
void enqueueStudent(int studentIndex);
int dequeueStudent();
void displayQueue(Student students[]);

//linked list functions
void insertStudent(int id, string name, int roomNumber, int seatNumber);
void searchStudent(int id);
bool deleteStudent (int id);
Room* findAvailableRoom();
void displayRoom();

//BST functions
void insertStudent(int id, string name, int roomNumber, int seatNumber);
void searchStudent(int id);
bool deleteStudent(int id);
void displayBST();
void displayPreOrderBST();

//Sorting functions
void displaySortedStudents(Student students[], int studentCount);

int readInteger(string message){
    int value;
    while (true){
        cout << message;
        cin >> value;
        if (cin.fail())
        {
            cout << "Invalid input. Please enter a whole number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n' );
            return value;

        }
    }
}

int findStudentIndex(int id){
    for (int i = 0; i < studentCount; i++)
    {
        if (students[i].id == id)
        {
            return i;
        }
    }
    return -1;
}

void registerStudent()
{
    if (studentCount == MAX_STUDENTS)
    {
        cout << "student list is full.\n";
        return;
    }
    int id = readInteger("Enter positive student ID: ");
    if (id <= 0)
    {
        cout << "Student ID must be greater than zero.\n";
        return;
    }
    if (findStudentIndex(id) != -1)
    {
    cout << "This student ID is already registered.\n";
    return;}

    string name;
    cout << "Enter student name (one word): ";
    cin >> name;

    student [studentCount].id = id;
    student [studentCount].name = name;
    student [studentCount].roomNumber= 0;
    student [studentCount].seatNumber= 0;
    student [studentCount].allocated = false;

    enqueueStudent(studentCount);
    studentCount++;
}

void allocatedNextStudent()
{
    if (isEmptyQueue())
    {
        cout << "The waiting Queue is empty. Register a studnt first.\n";
        return;
    }
    Room* roomPtr = findAvailableRoom();
    if (roomPtr == NULL)
    {
        cout << "There are no seats.\n";
        return;
    }
    int studentIndex = dequeueStudent();
    if (studentIndex == -1)
    {
        cout << "Queue is empty; no student was allocated.\n";
        return;
    }
     //find the first seat that isn't occupied.
     int availableSeatNumber= 0;
    
     for (int i = 0; i < roomPtr->seat_num; i++)
     {
        if (!roomPtr->seatOccupied[i])
        {
            availableSeatNumber = i + 1;
            break;
        }
     }
     if (availableSeatNumber == 0)
     {
        // Keep the queue unchanged if the room's seat data is inconsistent.
        enqueueStudent(studentIndex);
        cout << "No free seat was found in the selected room.\n";
        return; 
     }

roomPtr-> seatOccupied[availableSeatNumber - 1] = true;
students[studentIndex]. roomNumber = roomPtr-> roomNumber;
students[studentIndex]. seatNumaber =  availableSeatNumber;
students[studentIndex].allocated= true;

roomPtr->availableSeats--;

insertStudents(students [studentIndex].id,
               students[studentIndex].name,
               students[studntIndex].roomNumber,
               students[studentIndex].seatNumber);

pushHistory(students[studentIndex].id);

cout << "Seat allocated successfully.\n";
cout << "Student: " << students[studentIndex].name << endl;
cout << "Room: " << students[studentsIndex].roomNumber << endl;
cout << "Seat: " << students[studentIndex].seatNumber << endl;
}

void cancelStudentAllocation()
{
    int id = readInteger("Enter allocated student ID to cancel: ");
    int studentIndex = findStudentIndex(id);

    if (studentIndex == -1 || !students[studentIndex].allocated)
    {
        cout << "This student does not have allocation.\n";
        return;
    }
    Room* roomPtr = searchRoom(students[studentIndex].roomNumber);
    if (roomPtr == NULL)
    {
        cout << "The student's room could not be found.\n";
        return;
    }
    if (deleteStudent(id))
    {
        int(seatIndex >= 0 && seatIndex < roomPtr->seat_num && roomPtr-> seatOccupied[seatIndex])
        {
            roomPtr-> seatOccupied[seatIndex] = false;
            roomPtr-> availableSeats++;

        }
        students[seatIndex].allocated= false;
        students[seatIndex].roomNumber= 0;
        students[seatIndex].seatNumber= 0;
        enqueueStudent(studentIndex);
        cout << "Allocation cancelled. Student returned to the waiting queue.\n";
    }
}



int main()
{
    insertRoom(101, 3);
    insertRoom(102, 3);
    insertRoom(103, 3);

    int choice;
    
    do
    {
        cout << "\n ***** EXAM HALL SEAT ALLOCATION SYSTEM ****\n";
        cout << "1. Register student\n";
        cout << "2. Allocate next student\n";
        cout << "3. Display waiting queue\n";
        cout << "4. Display rooms\n";
        cout << "5. Search allocated student bt ID\n";
        cout << "6. Display allocated students (Inorder)\n";
        cout << "7. Display allocation history\n";
        cout << "8. Remove top item from history stack\n";
        cout << "9. peek at  top history item\n";
        cout << "10. Display stack size\n";
        cout << "11. Display queue fronf and size\n";
        cout << "12. Add room\n";
        cout << "13. Delete room\n";
        cout << "14. Delete/cancel student allocation\n";
        cout << "15. Display BST Preorder traversal\n";
        cout << "16. Display students sorted by ID\n";
        cout << "0. Exit\n";

        choice = readInteger("Enter your choice: ");
        
        if (choice == 1)
        {
            registerStudent();
        }
        else if (choice == 2)
        {
            allocateNextStudent();
        }
        else if (choice == 3)
        {
            displayQueue(students);
        }
        else if (choice == 4)
        {
            displayRooms();
        }
        else if (choice == 5)
        {
            if (studentCount == 0)
            {
                cout << "No students have been registered.\n";
            }
            else {
                int id = readInteger("Enter student ID to search: ");
                searchStudent(id);
            }
        }
        else if (choice == 6)
        {
            displayBST();
        }
        else if(choice == 7)
        { 
            displayHistory();
        }
        else if (choice == 8)
        {
            popHistory();
        }
        else if (choice == 9)
        {
            peekHistory();
        }
        else if (choice == 10)
        {
            cout << "Stack size: " << stackSize()<< endl;

        }
        else if (choice == 11)
        {
            if (isEmptyQueue())
            {
                cout << "Waiting queue is empty.\n";

            }
            else 
            {
                int frontIndex = frontQueue();
                cout << "Front student ID: " << students[frontIndex].id << endl;

            }
        }
        else if (choice == 12)
        {
            int roomNumber = readInteger("Eneter room number: ");
            int capacity = readInteger("Enter room capacity: ");

            if (roomNumber <= 0 || capacity <= 0)
            {
                cout << "Room number and capacity must be positive.\n";

            }
            else
            {
                insertRoom(roomNumber, capacity);
            }
        }
        else if (choice == 13)
        {
            int roomNumber = readInteger("Enter room numbet to delete:  ");
            deleteRoom(roomNumber);
        }
else if (choice == 14)
{
    cancelStudentAllocation();
}
else if (choice == 15)
{
    displayPreOrderBST();
}
else if (choice == 16)
{
    displaySortedStudents(students, studentCount);
}
else if (choice == 0)
{
    cout << "program ended!\n";
}
else 
{
    cout << "Invalid menu choice. Choose a number from 0 to 16.\n";
}
} while (choice != 0);
return 0;

}