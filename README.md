# Emergency Response Dispatch System (ERDS Lite)

## Overview

ERDS Lite is a console-based Emergency Response Dispatch System developed in C++ as a Data Structures Lab project. The system manages emergency incidents, vehicle dispatching, city navigation, historical records, maintenance tasks, and command history using custom implementations of fundamental data structures.

## Features

* Log and manage emergency incidents
* Dispatch the nearest available emergency vehicle
* Manage vehicle records and status updates
* Maintain a city map with connected locations
* Store and search historical incident records
* Track maintenance and administrative tasks
* Record dispatcher command history
* Save and load system state using text files

## Data Structures Used

| Data Structure | Purpose                                       |
| -------------- | --------------------------------------------- |
| Min Heap       | Prioritize incidents based on urgency         |
| Hash Table     | Fast vehicle lookup and management            |
| Graph + BFS    | Find the nearest available vehicle            |
| AVL Tree       | Store historical incident records efficiently |
| Queue          | Manage pending maintenance tasks              |
| Stack          | Maintain dispatcher command history           |

## Technologies

* C++
* Object-Oriented Programming (OOP)
* File Handling
* Custom Data Structure Implementations

## Key Learning Outcomes

* Practical implementation of core data structures
* Integration of multiple data structures within a single system
* Debugging memory and file-handling issues
* Managing persistent data storage
* Designing modular and maintainable C++ applications

## Project Structure


├── main.cpp
├── DispatchSystem.cpp
├── DispatchSystem.h
├── incidentMinHeap.*
├── vehicleHashTable.*
├── cityMapGraph.*
├── historicalAVL.*
├── taskQueue.*
├── commandStack.*
└── README.md


## Future Improvements

* Graphical User Interface (GUI)
* Real-time route optimization
* Advanced incident analytics
* Multi-user support

## Authors
Naila Atif
Tayyaba Iqbal
Minahil Bashir
Developed as a Data Structures Lab Project.
