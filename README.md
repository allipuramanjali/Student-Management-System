# Student Management System (C++)

A console-based Student Management System built using C++ and Object-Oriented Programming.

## Features
- Add student records
- View all student records
- Search by student ID
- Update student details
- Delete student records
- Save records in `students.txt` so data remains available after restarting the program

## Concepts used
- Classes and objects
- Encapsulation
- Constructors
- `vector` for storing student records
- File handling (`ifstream` and `ofstream`)
- Functions and loops

## Requirements
- A C++ compiler (G++ recommended)

## Compile and run

### Linux / macOS
```bash
g++ -std=c++17 main.cpp -o student_management
./student_management
```

### Windows (MinGW)
```bash
g++ -std=c++17 main.cpp -o student_management.exe
student_management.exe
```

## Data file
The program automatically creates/updates `students.txt` in the same folder when records are added, updated, or deleted.

## Resume description
**Student Management System | C++, OOP**
- Developed a console-based application to manage student records using Object-Oriented Programming.
- Implemented adding, viewing, searching, updating, and deleting student details.
- Used a vector for in-memory storage and file handling to save records between runs.
