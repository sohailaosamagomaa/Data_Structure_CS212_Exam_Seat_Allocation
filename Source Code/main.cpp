#include <iostream>
#include <string>
#include <limits>
using namespace std;

struct Student {
    int id;
    string name;
    int roomNumber;
    int seatNumber;
    bool allocated;
};

struct Room {
    int roomNumber;
    int capacity;
    int availableSeats;
    bool* seatOccupied;
    Room* next;
};

const int MAX_STUDENTS = 100;
Student students[MAX_STUDENTS];
int studentCount = 0;

// Stack
bool isEmptyStack();
int StackSize();
void pushHistory(int studentID);
void popHistory();
void peekHistory();
void displayHistory();

// Queue
bool isEmptyQueue();
int sizeQueue();
int frontQueue();
void enqueueStudent(int studentIndex);
int dequeueStudent();
void displayQueue(Student students[]);

// Rooms (linked list)
void insertRoom(int number, int capacity);
Room* searchRoom(int number);
bool deleteRoom(int number);
Room* findAvailableRoom();
void displayRooms();

// Binary search tree
void insertStudent(int id, string name, int roomNumber, int seatNumber);
void searchStudent(int id);
bool deleteStudent(int id);
void displayBST();
void displayPreOrderBST();

// Sorting
void displaySortedStudents(Student students[], int studentCount);

int readInteger(const string& message) {
    int value;
    while (true) {
        cout << message;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid input. Please enter a whole number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

int findStudentIndex(int id) {
    for (int i = 0; i < studentCount; ++i) {
        if (students[i].id == id) return i;
    }
    return -1;
}

void registerStudent() {
    if (studentCount >= MAX_STUDENTS) {
        cout << "Student list is full.\n";
        return;
    }

    int id = readInteger("Enter positive student ID: ");
    if (id <= 0) {
        cout << "Student ID must be greater than zero.\n";
        return;
    }
    if (findStudentIndex(id) != -1) {
        cout << "This student ID is already registered.\n";
        return;
    }

    string name;
    cout << "Enter student name (one word): ";
    cin >> name;

    students[studentCount] = {id, name, 0, 0, false};
    enqueueStudent(studentCount);
    ++studentCount;
}

void allocateNextStudent() {
    if (isEmptyQueue()) {
        cout << "The waiting queue is empty. Register a student first.\n";
        return;
    }

    Room* roomPtr = findAvailableRoom();
    if (roomPtr == NULL) {
        cout << "There are no available seats.\n";
        return;
    }

    int availableSeatNumber = 0;
    for (int i = 0; i < roomPtr->capacity; ++i) {
        if (!roomPtr->seatOccupied[i]) {
            availableSeatNumber = i + 1;
            break;
        }
    }
    if (availableSeatNumber == 0) {
        cout << "No free seat was found in the selected room.\n";
        return;
    }

    int studentIndex = dequeueStudent();
    if (studentIndex == -1) {
        cout << "Queue is empty; no student was allocated.\n";
        return;
    }

    roomPtr->seatOccupied[availableSeatNumber - 1] = true;
    students[studentIndex].roomNumber = roomPtr->roomNumber;
    students[studentIndex].seatNumber = availableSeatNumber;
    students[studentIndex].allocated = true;
    --roomPtr->availableSeats;

    insertStudent(students[studentIndex].id, students[studentIndex].name,
                  students[studentIndex].roomNumber, students[studentIndex].seatNumber);
    pushHistory(students[studentIndex].id);

    cout << "Seat allocated successfully.\n"
         << "Student: " << students[studentIndex].name << '\n'
         << "Room: " << students[studentIndex].roomNumber << '\n'
         << "Seat: " << students[studentIndex].seatNumber << '\n';
}

void cancelStudentAllocation() {
    int id = readInteger("Enter allocated student ID to cancel: ");
    int studentIndex = findStudentIndex(id);

    if (studentIndex == -1 || !students[studentIndex].allocated) {
        cout << "This student does not have an allocation.\n";
        return;
    }

    Room* roomPtr = searchRoom(students[studentIndex].roomNumber);
    if (roomPtr == NULL) {
        cout << "The student's room could not be found.\n";
        return;
    }

    int seatIndex = students[studentIndex].seatNumber - 1;
    if (seatIndex < 0 || seatIndex >= roomPtr->capacity || !roomPtr->seatOccupied[seatIndex]) {
        cout << "The student's seat information is invalid.\n";
        return;
    }

    if (deleteStudent(id)) {
        roomPtr->seatOccupied[seatIndex] = false;
        ++roomPtr->availableSeats;
        students[studentIndex].allocated = false;
        students[studentIndex].roomNumber = 0;
        students[studentIndex].seatNumber = 0;
        enqueueStudent(studentIndex);
        cout << "Allocation cancelled. Student returned to the waiting queue.\n";
    }
}

int main() {
    insertRoom(101, 3);
    insertRoom(102, 3);
    insertRoom(103, 3);

    int choice;
    do {
        cout << "\n***** EXAM HALL SEAT ALLOCATION SYSTEM *****\n"
             << "1. Register student\n"
             << "2. Allocate next student\n"
             << "3. Display waiting queue\n"
             << "4. Display rooms\n"
             << "5. Search allocated student by ID\n"
             << "6. Display allocated students (Inorder)\n"
             << "7. Display allocation history\n"
             << "8. Remove top item from history stack\n"
             << "9. Peek at top history item\n"
             << "10. Display stack size\n"
             << "11. Display queue front and size\n"
             << "12. Add room\n"
             << "13. Delete room\n"
             << "14. Cancel student allocation\n"
             << "15. Display BST Preorder traversal\n"
             << "16. Display students sorted by ID\n"
             << "0. Exit\n";

        choice = readInteger("Enter your choice: ");
        switch (choice) {
            case 1: registerStudent(); break;
            case 2: allocateNextStudent(); break;
            case 3: displayQueue(students); break;
            case 4: displayRooms(); break;
            case 5:
                if (studentCount == 0) cout << "No students have been registered.\n";
                else searchStudent(readInteger("Enter student ID to search: "));
                break;
            case 6: displayBST(); break;
            case 7: displayHistory(); break;
            case 8: popHistory(); break;
            case 9: peekHistory(); break;
            case 10: cout << "Stack size: " << StackSize() << '\n'; break;
            case 11:
                if (isEmptyQueue()) cout << "Waiting queue is empty.\n";
                else cout << "Front student ID: " << students[frontQueue()].id
                          << "\nQueue size: " << sizeQueue() << '\n';
                break;
            case 12: {
                int roomNumber = readInteger("Enter room number: ");
                int capacity = readInteger("Enter room capacity: ");
                if (roomNumber <= 0 || capacity <= 0)
                    cout << "Room number and capacity must be positive.\n";
                else insertRoom(roomNumber, capacity);
                break;
            }
            case 13: deleteRoom(readInteger("Enter room number to delete: ")); break;
            case 14: cancelStudentAllocation(); break;
            case 15: displayPreOrderBST(); break;
            case 16: displaySortedStudents(students, studentCount); break;
            case 0: cout << "Program ended!\n"; break;
            default: cout << "Invalid menu choice. Choose a number from 0 to 16.\n";
        }
    } while (choice != 0);

    return 0;
}
