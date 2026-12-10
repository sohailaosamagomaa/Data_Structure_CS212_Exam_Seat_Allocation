#include <iostream>
using namespace std;

struct Student
{
    int id;
    string name;
    int roomNumber;
    int seatNumber;
    bool allocated;
};

int waitingQueue[100];
int queueSize = 0;

bool isEmptyQueue()
{
    return queueSize == 0;
}

int sizeQueue()
{
    return queueSize;
}

int frontQueue()
{
    if (isEmptyQueue())
    {
        return -1;
    }

    return waitingQueue[0];
}

void enqueueStudent(int studentIndex)
{
    if (queueSize == 100)
    {
        cout << "Waiting queue is full.\n";
    }
    else
    {
        waitingQueue[queueSize] = studentIndex;
        queueSize++;
        cout << "Student added to the waiting queue.\n";
    }
}

int dequeueStudent()
{
    if (isEmptyQueue())
    {
        return -1;
    }

    int studentIndex = waitingQueue[0];

    for (int i = 0; i < queueSize - 1; i++)
    {
        waitingQueue[i] = waitingQueue[i + 1];
    }

    queueSize--;
    return studentIndex;
}

void displayQueue(Student students[])
{
    if (isEmptyQueue())
    {
        cout << "The waiting queue is empty.\n";
    }
    else
    {
        cout << "Waiting student IDs:\n";
        for (int i = 0; i < queueSize; i++)
        {
            cout << students[waitingQueue[i]].id << endl;
        }
        cout << "Queue size: " << sizeQueue() << endl;
    }
}
