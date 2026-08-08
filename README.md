# Student Record Management System (C)

A simple CLI-based Student Record Management System written in C.
Records are stored persistently in a binary file (`students.dat`), so data
survives across program runs.

## Features
- Add a new student record (Roll No, Name, Marks)
- View all student records
- Search a student by Roll Number
- Update an existing student's details
- Delete a student record

## Concepts Used
- Structs
- File I/O (binary read/write, `fread`/`fwrite`)
- Functions & modular code
- Basic CRUD logic (Create, Read, Update, Delete)

## How to Build & Run

```bash
gcc -o student_record student_record.c
./student_record
```

On Windows (MinGW):
```bash
gcc -o student_record.exe student_record.c
student_record.exe
```

## Sample Menu
```
===== STUDENT RECORD MANAGEMENT SYSTEM =====
1. Add Student
2. View All Students
3. Search Student by Roll No
4. Update Student
5. Delete Student
6. Exit
```

## Possible Extensions
- Add sorting (by roll no / marks)
- Add input validation
- Export records to CSV
- Convert to a GUI version later

## Author
Mayank Chaturvedi