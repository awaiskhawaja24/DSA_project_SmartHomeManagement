# DSA_project_SmartHomeManagement
Holiday Home Management System
CS2003 – Data Structures & Business Applications | Final Project
Language: C++ | Interface: Console-based application
Project Overview
The Holiday Home Management System is a menu-driven C++ application designed to help holiday-home businesses manage rental properties, guest bookings, cleaning schedules, maintenance requests and financial performance. It demonstrates how data structures and algorithms can be applied to practical business operations.
Business Problem
Managing multiple rental properties involves tracking reservations, avoiding overlapping bookings, scheduling cleaning after guest check-out, prioritizing maintenance issues and monitoring revenue and expenses. The system brings these activities together in a single application and uses graph algorithms to identify shorter travel routes for cleaning and maintenance staff.
Key Features
- Apartment management: Add and view properties, list them by price, search within a budget, and check cleaning and maintenance conditions.
- Booking management: Create, cancel and undo bookings, prevent overlapping reservations, process guest check-outs, and view booking history. A 10% discount applies to stays of seven nights or more.
- Cleaning management: Process cleaning tasks in first-in, first-out order and calculate service and travel expenses.
- Maintenance management: Prioritize emergency, important and routine repair requests. Properties with open maintenance issues are blocked from new bookings.
- Financial reporting: Track booked and earned revenue, cleaning and maintenance expenses, profit, occupancy rate, average daily rate (ADR), and revenue per available night (RevPAR). View the top three properties by booked revenue and export the business report to holiday_report.txt.
- Road network: Add roads, display the network, traverse locations, find shortest routes and calculate minimum spanning trees.
- Searching and sorting: Search apartments and guest bookings, sort properties by price, revenue or bedrooms, and compare sorting algorithms by execution time and number of comparisons.
Data Structures Used
Data Structure	Application in the Project
Dynamic Array	Stores apartment records and temporary collections.
Doubly Linked List	Maintains booking history in both chronological directions.
Singly Linked List	Implements the stack, queue and graph adjacency lists.
Stack	Undoes the most recent eligible booking using LIFO.
Queue	Manages cleaning tasks using FIFO.
Binary Search Tree (BST)	Indexes apartments by price for sorted display and budget searches.
AVL Tree	Indexes bookings by ID and maintains a balanced search tree.
Min-Heap / Priority Queue	Prioritizes maintenance requests and supports Dijkstra's and Prim's algorithms.
Max-Heap	Identifies the highest-revenue apartments.
Weighted Undirected Graph	Represents roads between the main office and properties.


Algorithms Implemented
Category	Algorithms
Searching	Linear search, iterative binary search, recursive binary search
Sorting	Bubble sort, selection sort, insertion sort, merge sort, quicksort
Graph Traversal	Breadth-first search (BFS), depth-first search (DFS)
Shortest Path	Dijkstra's algorithm
Minimum Spanning Tree	Prim's algorithm, Kruskal's algorithm
Recursion	Tree traversals, DFS, sorting, binary search, revenue calculation and path printing


The main data structures and sorting algorithms are implemented manually. The C++ standard library is used for general utilities, and std::sort is included as a reference in the sorting benchmark.
How to Run
Requirements
- A C++ compiler supporting C++17 (for example, GCC/MinGW).
- A terminal or a C++ IDE.
Compile and Run
Download the source file and open a terminal in the folder containing it. The commands below assume the source file is named main.cpp.

Windows (PowerShell with g++ installed):
g++ -std=c++17 main.cpp -o holiday_home.exe
.\holiday_home.exe
macOS / Linux (with a C++ compiler installed):
g++ -std=c++17 main.cpp -o holiday_home
./holiday_home
If the source file still has its original name, main 2.cpp, replace main.cpp in the compile command with "main 2.cpp".
Main Menu
1. Apartments
2. Bookings
3. Cleaning queue
4. Maintenance
5. Revenue & business report
6. Road network (graph algorithms)
7. Search, sort & benchmark
8. Load sample data
0. Exit
For a quick demonstration, select 8. Load sample data in a new session. This loads six apartments, eight bookings, three maintenance requests and a sample road network. You can then explore the other modules without entering all the records manually.
Project Scope
The application supports up to 99 apartments and uses a 365-day booking calendar. Records are stored in memory during execution and are not automatically saved between sessions. Business reports can be exported as a text file. Reported profit accounts for the cleaning and maintenance expenses tracked by the application; it is not a full accounting statement.
Academic Purpose
This project was developed as part of CS2003 – Data Structures & Business Applications to demonstrate the practical use of linear and hierarchical data structures, graph algorithms, searching, sorting and recursion in a business management system.
