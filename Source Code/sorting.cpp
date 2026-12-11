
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

void sortStudents(Student students[], int studentCount)
{
	for (int i = 0; i < studentCount - 1; i++)
	{
		for (int j = 0; j < studentCount - i - 1; j++)
		{
			if (students[j].id > students[j + 1].id)
			{
				Student temp = students[j];
				students[j] = students[j + 1];
				students[j + 1] = temp;
			}
		}
	}
}

void displaySortedStudents(Student students[], int studentCount)
{
	if (studentCount == 0)
	{
		cout << "there are no registered students " << endl;
		return;
	}

	Student sortedStudents[100];
	for (int i = 0; i < studentCount; i++)
	{
		sortedStudents[i] = students[i];
	}

	sortStudents(sortedStudents, studentCount);

	cout << endl << "students sorted by id:" << endl;
	for (int i = 0; i < studentCount; i++)
	{
		cout << "ID :" << sortedStudents[i].id << "|Name:" << sortedStudents[i].name;
		if (sortedStudents[i].allocated)
		{
			cout << "|Room:" << sortedStudents[i].roomNumber << "|Seat:" << sortedStudents[i].seatNumber;
		}
		else
		{
			cout << "|waiting for a seat ";
		}
		cout << endl;
	}
}
