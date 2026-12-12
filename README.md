# CS212 - Exam Hall Seat Allocation System

Course project for **CS212 Data Structures** (Fall 2026-2027), College of Information Technology, Misr University for Science and Technology.

A menu-driven C++ console application that registers students, keeps them in a waiting queue, and allocates them to exam rooms and seats. The Stack, Queue, Linked List and Binary Search Tree are all implemented manually (no STL containers).

Repository: https://github.com/sohailaosamagomaa/Data_Structure_CS212_Exam_Seat_Allocation

## Project structure

```
CS212_Exam_Hall_Allocation/
  README.md
  Source_code/     main.cpp, stack.cpp, queue.cpp, linkedlist.cpp, bst.cpp, sorting.cpp
  Report/          project report (PDF)
  Screenshots/     screenshots of the test cases
  Tests/           test cases and complexity analysis (PDF)
```

## How to compile and run

All six `.cpp` files must be compiled together. Compiling `main.cpp` alone fails with "undefined reference" errors.

### g++ (command line)

Open a terminal in the `Source_code` folder and run:

```
g++ main.cpp bst.cpp linkedlist.cpp queue.cpp sorting.cpp stack.cpp -o seatapp
```

Then run `./seatapp` (Windows: `.\seatapp.exe`).

### Visual Studio

1. Create a new **Console App** (C++) project.
2. Delete the default `.cpp` file.
3. Add **all six** `.cpp` files from the `Source_code` folder as Source Files (Add > Existing Item).
4. Press `Ctrl + F5` to build and run.

## Data structures

| Structure | File | Implementation | Role in the system |
|---|---|---|---|
| Stack | `stack.cpp` | Array of 100 student IDs with `topIndex` | Allocation history: the ID of every student who received a seat, latest on top (LIFO) |
| Queue | `queue.cpp` | Array of 100 student indexes | Students waiting for a seat, served in registration order (FIFO) |
| Linked List | `linkedlist.cpp` | Singly linked list of `Room` nodes | Exam rooms: number, capacity, available seats and an array of seat flags |
| Binary Search Tree | `bst.cpp` | Nodes with ID, name, room, seat | Allocated students, lookup by ID, inorder and preorder display |
| Bubble Sort | `sorting.cpp` | Sorts a copy of the student array | Displays all registered students sorted by ID |

`main.cpp` holds the menu, input validation, registration, allocation and cancellation, which connect the four structures.

## Features (menu)

| No. | Option |
|---|---|
| 1 | Register student |
| 2 | Allocate next student |
| 3 | Display waiting queue |
| 4 | Display rooms |
| 5 | Search allocated student by ID |
| 6 | Display allocated students (Inorder) |
| 7 | Display allocation history |
| 8 | Remove top item from history stack (removes the history entry only, it does not undo the allocation) |
| 9 | Peek at top history item |
| 10 | Display stack size |
| 11 | Display queue front and size |
| 12 | Add room |
| 13 | Delete room (only if it has no allocated seats) |
| 14 | Cancel student allocation (frees the seat and returns the student to the waiting queue) |
| 15 | Display BST Preorder traversal |
| 16 | Display students sorted by ID (Bubble Sort) |
| 0 | Exit |

## Typical workflow

1. **Register** a student (option 1): the student is stored and joins the waiting queue.
2. **Allocate** (option 2): the first student in the queue gets the first free seat of the first room that has one. The student is inserted in the BST and the ID is pushed on the history stack.
3. **Search** (option 5) or **display** (options 4, 6, 15) to check the result.
4. **Cancel** (option 14) if needed: the student is deleted from the BST, the seat becomes free, and the student goes to the rear of the queue.

The program starts with three rooms: 101, 102 and 103, each with 3 seats.

## Limits and known limitations

- At most 100 registered students, 100 waiting-queue entries and 100 history entries.
- Student names are one word (the program reads the name with `cin >> name`).
- Only allocated students are stored in the BST, so a student who is still waiting cannot be found by option 5.
- The history stack is a log of allocations: cancelling an allocation does not remove its ID from the history.
- The BST is not self-balancing (worst case O(n)), and the array queue shifts its elements on dequeue (O(n)).
- Data is kept in memory only, and is lost when the program exits.

## Team members

| Name | University ID | Responsibility |
|---|---|---|
| Jana Mohamed Elsayed | 200066005 | Stack (`stack.cpp`) |
| Alzahraa Hamdy Salama | 200087952 | Queue (`queue.cpp`) |
| Sohaila Osama Gomaa | 200068498 | Linked List (`linkedlist.cpp`) |
| Mariam Medhat Abdellatif | 200079011 | Binary Search Tree (`bst.cpp`) |
| Omar Abdo Hassan | 200066912 | Sorting (`sorting.cpp`) |
| Malak Hany Mohamed | 200067169 | Main program and integration (`main.cpp`) |

Registered practical section [ 7237 , 7233]
