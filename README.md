# Student Management System (C++)

A clean, menu-driven **Console-Based Student Management System** written in modern C++ using
**Object-Oriented Programming** and **file handling**. Student records are kept in memory with a
`std::vector` and saved permanently to a data file so they survive between runs.

---

## Features

- **Add Student** — enter ID, name, age, and course (duplicate IDs are rejected).
- **Display All Students** — neatly formatted, aligned table.
- **Search by ID** — find a single student instantly.
- **Search by Name** — case-insensitive; shows every match.
- **Update Student** — change name, age, or course (press Enter to keep a field unchanged).
- **Delete Student** — remove a record by ID.
- **Permanent storage** — everything is saved to `students.dat` after each change and reloaded at startup.
- **Robust input handling** — typing letters where a number is expected won't crash the program; it re-prompts.

---

## Project Structure

```
c++student/
├── student_management.cpp    # Full source code (OOP + file handling)
├── student_management.exe    # Compiled, standalone Windows executable
├── students.dat              # Auto-generated data file (created on first save)
└── README.md                 # This file
```

---

## Requirements

- A C++ compiler supporting **C++11 or newer** (C++17 recommended).
  - This project was built and tested with **MinGW-w64 g++ 16.1.0** on Windows.
- No third-party libraries — **standard library only**.

---

## How to Build

### Option A — Run the prebuilt executable (Windows)

A standalone `student_management.exe` is already included (compiled with `-static`, so it needs no extra DLLs):

```powershell
cd c:\Users\aradhyak\c++student
.\student_management.exe
```

### Option B — Compile with g++ (MinGW-w64)

```powershell
cd c:\Users\aradhyak\c++student
g++ -std=c++17 -static -o student_management.exe student_management.cpp
.\student_management.exe
```

If `g++` is not on your PATH, use the full path to the installed compiler:

```powershell
$gpp = "C:\Users\aradhyak\AppData\Local\Microsoft\WinGet\Packages\BrechtSanders.WinLibs.POSIX.UCRT_Microsoft.Winget.Source_8wekyb3d8bbwe\mingw64\bin\g++.exe"
& $gpp -std=c++17 -static -o student_management.exe student_management.cpp
.\student_management.exe
```

To add `g++` to your PATH permanently (restart the terminal afterward):

```powershell
$bin = "C:\Users\aradhyak\AppData\Local\Microsoft\WinGet\Packages\BrechtSanders.WinLibs.POSIX.UCRT_Microsoft.Winget.Source_8wekyb3d8bbwe\mingw64\bin"
[Environment]::SetEnvironmentVariable("Path", $env:Path + ";" + $bin, "User")
```

### Option C — Compile with Visual Studio (MSVC)

From a *Developer PowerShell for VS*:

```powershell
cl /EHsc /std:c++17 student_management.cpp
.\student_management.exe
```

### Option D — Compile on Linux / macOS

```bash
g++ -std=c++17 -o student_management student_management.cpp
./student_management
```

---

## How to Use

When the program starts, you'll see the menu:

```
====== STUDENT MANAGEMENT SYSTEM ======
1. Add Student
2. Display All Students
3. Search Student by ID
4. Search Student by Name
5. Update Student
6. Delete Student
7. Exit
=======================================
Enter your choice (1-7):
```

Type the number of the option you want and press **Enter**, then follow the on-screen prompts.

---

## Example Session

**1) Add two students** (menu `1`):

```
----- Add Student -----
  Enter ID     : 101
  Enter Name   : Aradhya
  Enter Age    : 20
  Enter Course : CSE

  Student Added Successfully!
```

**2) Display all students** (menu `2`):

```
----- Student List -----
+--------+----------------------+-----+-----------------+
| ID     | Name                 | Age | Course          |
+--------+----------------------+-----+-----------------+
| 101    | Aradhya              |  20 | CSE             |
| 102    | Bhavna               |  21 | Electronics     |
+--------+----------------------+-----+-----------------+
  Total: 2 student(s)
```

**3) Search by ID** (menu `3`, enter `101`):

```
  Student Found:
  ID: 101 | Name: Aradhya | Age: 20 | Course: CSE
```

**4) Search by Name** (menu `4`, enter `bhavna` — case-insensitive):

```
  Search Results:
  ID: 102 | Name: Bhavna | Age: 21 | Course: Electronics
```

**5) Update a student** (menu `5`, enter `101`):

```
  Current details:
  ID: 101 | Name: Aradhya | Age: 20 | Course: CSE
  (Leave a field blank and press Enter to keep the current value)
  New Name   [Aradhya] : Aradhya Kumar
  New Age    [20] :
  New Course [CSE] :

  Student Updated Successfully!
  ID: 101 | Name: Aradhya Kumar | Age: 20 | Course: CSE
```

**6) Delete a student** (menu `6`, enter `102`):

```
  Student Deleted Successfully!
```

**7) Exit** (menu `7`) — saves all data and quits:

```
  Saving and exiting... Goodbye!
```

---

## Design Overview

### `Student` class
Encapsulates a single record.

| Member            | Purpose                                              |
|-------------------|------------------------------------------------------|
| `id, name, age, course` | Private data fields                            |
| `inputStudent()`  | Reads a new student's details from the user          |
| `updateStudent()` | Edits name / age / course (keeps blanks unchanged)   |
| `displayStudent()`| Prints one record in `key: value` form               |
| `displayTableRow()`| Prints one aligned row for the table view           |
| `getId(), getName(), getAge(), getCourse()` | Accessors                  |
| `writeToStream() / readFromStream()` | Save/load a record to/from file   |

### `StudentSystem` class
Manages the collection and all operations.

| Member               | Purpose                                          |
|----------------------|--------------------------------------------------|
| `vector<Student> students` | In-memory list of all records              |
| `loadFromFile()`     | Loads records from `students.dat` at startup     |
| `saveToFile()`       | Saves all records (called after every change)    |
| `addStudent()`       | Adds a record with duplicate-ID protection       |
| `displayAllStudents()`| Prints the formatted table                      |
| `searchById(int)`    | Finds a student by ID                            |
| `searchByName(string)`| Finds students by name (case-insensitive)       |
| `updateStudent(int)` | Updates a record by ID                           |
| `deleteStudent(int)` | Removes a record by ID                           |

---

## Data File Format (`students.dat`)

Each student is stored as **four lines** (one field per line), which lets names and courses
contain spaces:

```
101
Aradhya Kumar
20
CSE
102
Bhavna
21
Electronics
```

> The file is created automatically on the first save. Deleting it simply resets the system to
> an empty list on the next run.

---

## Notes & Tips

- The executable is compiled with `-static`, so it runs on any Windows machine without needing
  the MinGW runtime DLLs.
- Data is saved **after every add / update / delete** and again on exit, so you won't lose records
  if you close the window.
- To start fresh, delete `students.dat`.
cd c:\Users\aradhyak\c++student
.\student_management.exe
