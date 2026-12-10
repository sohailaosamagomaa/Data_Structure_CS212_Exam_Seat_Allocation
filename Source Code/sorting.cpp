
#include <iostream>
#include <string>
using namespace std;

struct student
{
	int id;
	string Name;
	int RoomNumber;
	int SeatNumber;
	bool Allocated;
};
void sortstudents(student students[], int studentcount)
{
	for (int i = 0; i < studentcount - 1; i++)
	{
		for (int j = 0; j < studentcount - i - 1; j++)
		{
			if (students[j].id > students[j + 1].id)
			{
				student temp = students[j];
				students[j] = students[j + 1];
				students[j + 1] = temp;
			}
		}
	}
}
void displaySortedStudents(student students[], int studentcount)
{
	if (studentcount == 0)
	{
		cout << "there ara no registered students " << endl;
		return;
	}
	student sortedstudents[100];
	for (int i = 0; i < studentcount; i++)
	{
		sortedstudents[i] = students[i];
	}
	sortstudents(sortedstudents, studentcount);
	cout << endl << "students sorted by id:" << endl;
	for (int i = 0; i < studentcount; i++)
	{
		cout << "ID :" << sortedstudents[i].id << "|Name:" << sortedstudents[i].Name;
		if (sortedstudents[i].Allocated)
		{
			cout << "|Room:" << sortedstudents[i].RoomNumber << "|Seat:" << sortedstudents[i].SeatNumber;
		}
		else
		{
			cout << "|waiting for a seat ";
		}
		cout << endl;
	}
}
