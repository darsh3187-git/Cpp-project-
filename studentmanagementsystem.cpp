#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

// Structure to represent student data
struct Student {
    int id;
    string name;
    int age;
    string course;
    double gpa;
};

// Function Declarations
void addStudent();
void displayAllStudents();
void searchStudent();
void updateStudent();
void deleteStudent();
void saveAllToFile(const vector<Student>& students);
vector<Student> loadAllFromFile();

const string FILE_NAME = "students.txt";

int main() {
    int choice;

    do {
        cout << "\n=====================================\n";
        cout << "      STUDENT MANAGEMENT SYSTEM      \n";
        cout << "=====================================\n";
        cout << "1. Add New Student\n";
        cout << "2. Display All Students\n";
        cout << "3. Search Student by ID\n";
        cout << "4. Update Student Details\n";
        cout << "5. Delete Student Record\n";
        cout << "6. Exit\n";
        cout << "-------------------------------------\n";
        cout << "Enter your choice (1-6): ";
        
        while (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number between 1 and 6: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                displayAllStudents();
                break;
            case 3:
                searchStudent();
                break;
            case 4:
                updateStudent();
                break;
            case 5:
                deleteStudent();
                break;
            case 6:
                cout << "\nExiting application. Goodbye!\n";
                break;
            default:
                cout << "\nInvalid choice! Please try again.\n";
        }
    } while (choice != 6);

    return 0;
}

// Helper function to read all records from the file into memory
vector<Student> loadAllFromFile() {
    vector<Student> students;
    ifstream inFile(FILE_NAME);

    if (!inFile.is_open()) {
        return students;
    }

    Student s;
    while (inFile >> s.id) {
        inFile.ignore();
        getline(inFile, s.name);
        inFile >> s.age;
        inFile.ignore();
        getline(inFile, s.course);
        inFile >> s.gpa;
        inFile.ignore();

        students.push_back(s);
    }

    inFile.close();
    return students;
}

// Helper function to overwrite the file with the updated list of students
void saveAllToFile(const vector<Student>& students) {
    ofstream outFile(FILE_NAME, ios::trunc);

    if (!outFile.is_open()) {
        cout << "\nError opening file for writing!\n";
        return;
    }

    for (const auto& s : students) {
        outFile << s.id << "\n"
                << s.name << "\n"
                << s.age << "\n"
                << s.course << "\n"
                << s.gpa << "\n";
    }

    outFile.close();
}

// 1. Add a new student record
void addStudent() {
    vector<Student> students = loadAllFromFile();
    Student s;

    cout << "\n--- Add New Student ---\n";
    cout << "Enter Student ID: ";
    cin >> s.id;

    for (const auto& existing : students) {
        if (existing.id == s.id) {
            cout << "Error: A student with ID " << s.id << " already exists!\n";
            return;
        }
    }

    cin.ignore();
    cout << "Enter Full Name: ";
    getline(cin, s.name);

    cout << "Enter Age: ";
    cin >> s.age;

    cin.ignore();
    cout << "Enter Course: ";
    getline(cin, s.course);

    cout << "Enter GPA: ";
    cin >> s.gpa;

    students.push_back(s);
    saveAllToFile(students);

    cout << "\nStudent record added successfully!\n";
}

// 2. Display all records formatted in a table
void displayAllStudents() {
    vector<Student> students = loadAllFromFile();

    if (students.empty()) {
        cout << "\nNo student records found.\n";
        return;
    }

    cout << "\n-----------------------------------------------------------------------\n";
    cout << left << setw(8) << "ID"
         << setw(25) << "Name"
         << setw(8) << "Age"
         << setw(20) << "Course"
         << setw(8) << "GPA" << "\n";
    cout << "-----------------------------------------------------------------------\n";

    for (const auto& s : students) {
        cout << left << setw(8) << s.id
             << setw(25) << s.name
             << setw(8) << s.age
             << setw(20) << s.course
             << fixed << setprecision(2) << setw(8) << s.gpa << "\n";
    }
    cout << "-----------------------------------------------------------------------\n";
}

// 3. Search student by ID
void searchStudent() {
    vector<Student> students = loadAllFromFile();
    if (students.empty()) {
        cout << "\nNo student records found.\n";
        return;
    }

    int searchId;
    cout << "\nEnter Student ID to search: ";
    cin >> searchId;

    for (const auto& s : students) {
        if (s.id == searchId) {
            cout << "\n--- Student Record Found ---\n";
            cout << "ID     : " << s.id << "\n";
            cout << "Name   : " << s.name << "\n";
            cout << "Age    : " << s.age << "\n";
            cout << "Course : " << s.course << "\n";
            cout << "GPA    : " << fixed << setprecision(2) << s.gpa << "\n";
            return;
        }
    }

    cout << "\nStudent with ID " << searchId << " not found.\n";
}

// 4. Update existing student details
void updateStudent() {
    vector<Student> students = loadAllFromFile();
    if (students.empty()) {
        cout << "\nNo student records found.\n";
        return;
    }

    int targetId;
    cout << "\nEnter Student ID to update: ";
    cin >> targetId;

    bool found = false;
    for (auto& s : students) {
        if (s.id == targetId) {
            found = true;
            cout << "\nEditing Record for ID: " << s.id << "\n";

            cin.ignore();
            cout << "Enter New Name (Current: " << s.name << "): ";
            getline(cin, s.name);

            cout << "Enter New Age (Current: " << s.age << "): ";
            cin >> s.age;

            cin.ignore();
            cout << "Enter New Course (Current: " << s.course << "): ";
            getline(cin, s.course);

            cout << "Enter New GPA (Current: " << s.gpa << "): ";
            cin >> s.gpa;

            break;
        }
    }

    if (found) {
        saveAllToFile(students);
        cout << "\nStudent record updated successfully!\n";
    } else {
        cout << "\nStudent with ID " << targetId << " not found.\n";
    }
}

// 5. Delete student record
void deleteStudent() {
    vector<Student> students = loadAllFromFile();
    if (students.empty()) {
        cout << "\nNo student records found.\n";
        return;
    }

    int targetId;
    cout << "\nEnter Student ID to delete: ";
    cin >> targetId;

    size_t initialSize = students.size();
    vector<Student> updatedStudents;

    for (const auto& s : students) {
        if (s.id != targetId) {
            updatedStudents.push_back(s);
        }
    }

    if (updatedStudents.size() < initialSize) {
        saveAllToFile(updatedStudents);
        cout << "\nStudent record deleted successfully!\n";
    } else {
        cout << "\nStudent with ID " << targetId << " not found.\n";
    }
}
