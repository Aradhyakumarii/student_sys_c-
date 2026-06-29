// ============================================================
//        CONSOLE-BASED STUDENT MANAGEMENT SYSTEM (C++)
// ------------------------------------------------------------
//  - Object-Oriented design (Student, StudentSystem)
//  - Permanent storage using file handling (students.dat)
//  - In-memory records stored in a std::vector
//  - Menu-driven, validated, and user friendly
// ============================================================

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <limits>
#include <algorithm>
#include <cctype>
#include <iomanip>

using namespace std;

// Name of the data file used for permanent storage.
const string DATA_FILE = "students.dat";

// ------------------------------------------------------------
//  Small input helpers (kept free so both classes can use them)
// ------------------------------------------------------------

// Reads a validated integer from the user, re-prompting on bad input.
int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            // Clear the rest of the line so later getline() calls work cleanly.
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        // Invalid input: clear error state and discard the bad characters.
        cout << "  Invalid input. Please enter a number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Reads a full line of text (allows names/courses with spaces).
string readLine(const string& prompt) {
    cout << prompt;
    string value;
    getline(cin, value);
    return value;
}

// Lowercase copy of a string, used for case-insensitive name search.
string toLower(const string& text) {
    string result = text;
    transform(result.begin(), result.end(), result.begin(),
              [](unsigned char c) { return static_cast<char>(tolower(c)); });
    return result;
}

// Horizontal border line that matches the table column widths.
void printTableBorder() {
    cout << "+--------+----------------------+-----+-----------------+\n";
}

// Column titles for the student table.
void printTableHeader() {
    printTableBorder();
    cout << "| " << left << setw(6)  << "ID"
         << " | " << left << setw(20) << "Name"
         << " | " << left << setw(3)  << "Age"
         << " | " << left << setw(15) << "Course"
         << " |\n";
    printTableBorder();
}

// ============================================================
//  CLASS: Student
//  Encapsulates the data and behaviour of a single student.
// ============================================================
class Student {
private:
    int id;
    string name;
    int age;
    string course;

public:
    // Default constructor (needed when reading records from file).
    Student() : id(0), age(0) {}

    // Convenience constructor.
    Student(int id, const string& name, int age, const string& course)
        : id(id), name(name), age(age), course(course) {}

    // ---- Accessors ----
    int getId() const { return id; }
    string getName() const { return name; }
    int getAge() const { return age; }
    string getCourse() const { return course; }

    void setId(int newId) { id = newId; }

    // Collect a brand-new student's details from the user.
    // Note: the ID is validated separately by StudentSystem to avoid duplicates.
    void inputStudent(int validatedId) {
        id = validatedId;
        name = readLine("  Enter Name   : ");
        age = readInt("  Enter Age    : ");
        course = readLine("  Enter Course : ");
    }

    // Modify name, age, and/or course. The ID is never changed here.
    void updateStudent() {
        cout << "  (Leave a field blank and press Enter to keep the current value)\n";

        string newName = readLine("  New Name   [" + name + "] : ");
        if (!newName.empty()) name = newName;

        string ageInput = readLine("  New Age    [" + to_string(age) + "] : ");
        if (!ageInput.empty()) {
            try {
                age = stoi(ageInput);
            } catch (...) {
                cout << "  Invalid age entered; keeping the previous value.\n";
            }
        }

        string newCourse = readLine("  New Course [" + course + "] : ");
        if (!newCourse.empty()) course = newCourse;
    }

    // Pretty-print a single record on one line (key: value style).
    void displayStudent() const {
        cout << "ID: " << id
             << " | Name: " << name
             << " | Age: " << age
             << " | Course: " << course << '\n';
    }

    // Print this record as an aligned row inside a table.
    void displayTableRow() const {
        cout << "| " << left  << setw(6)  << id
             << " | " << left  << setw(20) << name
             << " | " << right << setw(3)  << age
             << " | " << left  << setw(15) << course
             << " |\n";
    }

    // ---- File serialization ----
    // Each student is written as 4 lines so names/courses with spaces survive.
    void writeToStream(ofstream& out) const {
        out << id << '\n'
            << name << '\n'
            << age << '\n'
            << course << '\n';
    }

    // Reads one student (4 lines) from the file.
    // Returns false when the end of the file is reached.
    bool readFromStream(ifstream& in) {
        string idLine;
        if (!getline(in, idLine)) return false;        // No more records.
        if (idLine.empty()) return false;              // Trailing blank line.

        try {
            id = stoi(idLine);
        } catch (...) {
            return false;                              // Corrupt line; stop.
        }

        string ageLine;
        if (!getline(in, name)) return false;
        if (!getline(in, ageLine)) return false;
        if (!getline(in, course)) return false;

        try {
            age = stoi(ageLine);
        } catch (...) {
            age = 0;
        }
        return true;
    }
};

// ============================================================
//  CLASS: StudentSystem
//  Manages the collection of students and all operations.
// ============================================================
class StudentSystem {
private:
    vector<Student> students;

    // Returns the index of the student with the given ID, or -1 if missing.
    int findIndexById(int id) const {
        for (size_t i = 0; i < students.size(); ++i) {
            if (students[i].getId() == id) {
                return static_cast<int>(i);
            }
        }
        return -1;
    }

public:
    // Load existing records from the data file (called at program start).
    void loadFromFile() {
        ifstream in(DATA_FILE);
        if (!in) {
            // First run: file simply doesn't exist yet. Not an error.
            return;
        }
        students.clear();
        Student temp;
        while (temp.readFromStream(in)) {
            students.push_back(temp);
        }
        in.close();
    }

    // Persist all in-memory records to the data file.
    void saveToFile() const {
        ofstream out(DATA_FILE, ios::trunc);
        if (!out) {
            cout << "  Error: could not open " << DATA_FILE << " for writing.\n";
            return;
        }
        for (const Student& s : students) {
            s.writeToStream(out);
        }
        out.close();
    }

    // Feature 1: Add a new student (with duplicate-ID protection).
    void addStudent() {
        cout << "\n----- Add Student -----\n";
        int id = readInt("  Enter ID     : ");

        if (findIndexById(id) != -1) {
            cout << "  A student with ID " << id << " already exists. Aborting.\n";
            return;
        }

        Student newStudent;
        newStudent.inputStudent(id);
        students.push_back(newStudent);
        saveToFile();

        cout << "\n  Student Added Successfully!\n";
    }

    // Feature 2: Display all students in a clean, aligned table.
    void displayAllStudents() const {
        cout << "\n----- Student List -----\n";
        if (students.empty()) {
            cout << "  No student records found.\n";
            return;
        }
        printTableHeader();
        for (const Student& s : students) {
            s.displayTableRow();
        }
        printTableBorder();
        cout << "  Total: " << students.size() << " student(s)\n";
    }

    // Feature 3: Search by ID.
    void searchById(int id) const {
        int index = findIndexById(id);
        if (index == -1) {
            cout << "  Student with ID " << id << " not found.\n";
            return;
        }
        cout << "\n  Student Found:\n  ";
        students[index].displayStudent();
    }

    // Feature 4: Search by name (case-insensitive, shows all matches).
    void searchByName(const string& name) const {
        string target = toLower(name);
        bool found = false;

        cout << "\n  Search Results:\n";
        for (const Student& s : students) {
            if (toLower(s.getName()) == target) {
                cout << "  ";
                s.displayStudent();
                found = true;
            }
        }
        if (!found) {
            cout << "  No student named \"" << name << "\" was found.\n";
        }
    }

    // Feature 5: Update an existing student by ID.
    void updateStudent(int id) {
        int index = findIndexById(id);
        if (index == -1) {
            cout << "  Student with ID " << id << " not found.\n";
            return;
        }

        cout << "\n  Current details:\n  ";
        students[index].displayStudent();

        students[index].updateStudent();
        saveToFile();

        cout << "\n  Student Updated Successfully!\n  ";
        students[index].displayStudent();
    }

    // Feature 6: Delete a student by ID.
    void deleteStudent(int id) {
        int index = findIndexById(id);
        if (index == -1) {
            cout << "  Student with ID " << id << " not found.\n";
            return;
        }
        students.erase(students.begin() + index);
        saveToFile();
        cout << "\n  Student Deleted Successfully!\n";
    }
};

// ------------------------------------------------------------
//  Menu rendering and main program loop.
// ------------------------------------------------------------
void printMenu() {
    cout << "\n====== STUDENT MANAGEMENT SYSTEM ======\n"
         << "1. Add Student\n"
         << "2. Display All Students\n"
         << "3. Search Student by ID\n"
         << "4. Search Student by Name\n"
         << "5. Update Student\n"
         << "6. Delete Student\n"
         << "7. Exit\n"
         << "=======================================\n";
}

int main() {
    StudentSystem system;

    // Load any previously saved records before showing the menu.
    system.loadFromFile();

    cout << "Welcome to the Student Management System!\n";

    bool running = true;
    while (running) {
        printMenu();
        int choice = readInt("Enter your choice (1-7): ");

        switch (choice) {
            case 1:
                system.addStudent();
                break;
            case 2:
                system.displayAllStudents();
                break;
            case 3: {
                int id = readInt("\n  Enter ID to search: ");
                system.searchById(id);
                break;
            }
            case 4: {
                string name = readLine("\n  Enter Name to search: ");
                system.searchByName(name);
                break;
            }
            case 5: {
                int id = readInt("\n  Enter ID to update: ");
                system.updateStudent(id);
                break;
            }
            case 6: {
                int id = readInt("\n  Enter ID to delete: ");
                system.deleteStudent(id);
                break;
            }
            case 7:
                cout << "\n  Saving and exiting... Goodbye!\n";
                system.saveToFile();
                running = false;
                break;
            default:
                cout << "  Invalid choice. Please select a number from 1 to 7.\n";
                break;
        }
    }

    return 0;
}
