# DSA-Assignment-3
# DSA Assignment 3 - Food Delivery Order Management System

| | |
|---|---|
| **Name** | Muhammad Hammad |
| **Roll Number** | F24-0613 |
| **Assignment** | ASSIGNMENT 3 |
| **Section** | C |
| **Parameters** | RR = 13, T = 1, U = 3 |
| **Repository** | https://github.com/hammad12111/DSA-Assignment-3 |

## Project Description
A menu-driven C++ program that simulates a **Food Delivery Order Management System**.
It manages 11 orders (IDs 1301 to 1311) plus a VIP order (1399) using data structures
that are implemented manually. No STL containers are used.

## Implemented Data Structures and Operations
| Part | Data Structure | Operations |
|---|---|---|
| 1 | Queue (singly linked list) | enqueue, dequeue, front, isEmpty, display |
| 2 | Priority Queue (sorted linked list) | insert (FIFO for equal priority), serve, display |
| 3 | Deque (doubly linked list) | insertFront, insertRear, deleteFront, deleteRear, display |
| 4 | Linear Search and Binary Search | search with comparison count, low/mid/high trace, own insertion sort |

## Personalized Data
- N = 8 + (13 mod 5) = 11 records
- Priority(k) = ((5k + 1) mod 3) + 1
- VIP ID = 1399, Existing SearchID = 1303, MissingID = 1300

## How to Compile and Run
```
g++ -std=c++11 Source_Code/Assignment3.cpp -o assignment3
./assignment3          (Windows: assignment3.exe)
```
Choose an option from the menu (1 to 5 for each part, 6 runs all parts, 0 to exit).
The program banner shows the name, roll number, assignment number and the system date and time.

## Repository Structure
```
README.md
Source_Code/Assignment3.cpp
Screenshots/        (execution screenshots of each part)
Report/Assignment3_Report.pdf
```
