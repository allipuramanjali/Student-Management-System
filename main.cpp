#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <limits>
using namespace std;

class Student {
public:
    int id;
    string name;
    int age;
    string course;

    Student(int i, string n, int a, string c) {
        id = i;
        name = n;
        age = a;
        course = c;
    }
};

class StudentManagementSystem {
private:
    vector<Student> students;
    const string FILE_NAME = "students.txt";

    int findStudentIndex(int id) {
        for (int i = 0; i < (int)students.size(); i++) {
            if (students[i].id == id) return i;
        }
        return -1;
    }

    void saveToFile() {
        ofstream file(FILE_NAME);
        for (const Student &s : students) {
            file << s.id << "|" << s.name << "|" << s.age << "|" << s.course << "\n";
        }
    }

    void loadFromFile() {
        ifstream file(FILE_NAME);
        string line;
        while (getline(file, line)) {
            stringstream ss(line);
            string idText, name, ageText, course;
            getline(ss, idText, '|');
            getline(ss, name, '|');
            getline(ss, ageText, '|');
            getline(ss, course);

            if (!idText.empty() && !ageText.empty()) {
                students.emplace_back(stoi(idText), name, stoi(ageText), course);
            }
        }
    }

public:
    StudentManagementSystem() {
        loadFromFile();
    }

    void addStudent() {
        int id, age;
        string name, course;

        cout << "Enter student ID: ";
        cin >> id;

        if (findStudentIndex(id) != -1) {
            cout << "A student with this ID already exists.\n";
            return;
        }

        cout << "Enter student name: ";
        getline(cin >> ws, name);
        cout << "Enter age: ";
        cin >> age;
        cout << "Enter course: ";
        getline(cin >> ws, course);

        students.emplace_back(id, name, age, course);
        saveToFile();
        cout << "Student added successfully.\n";
    }

    void viewStudents() {
        if (students.empty()) {
            cout << "No student records found.\n";
            return;
        }

        cout << "\nID\tName\t\tAge\tCourse\n";
        cout << "---------------------------------------------\n";
        for (const Student &s : students) {
            cout << s.id << "\t" << s.name << "\t\t"
                 << s.age << "\t" << s.course << "\n";
        }
    }

    void searchStudent() {
        int id;
        cout << "Enter student ID to search: ";
        cin >> id;

        int index = findStudentIndex(id);
        if (index == -1) {
            cout << "Student not found.\n";
            return;
        }

        const Student &s = students[index];
        cout << "\nStudent found:\n";
        cout << "ID: " << s.id << "\nName: " << s.name
             << "\nAge: " << s.age << "\nCourse: " << s.course << "\n";
    }

    void updateStudent() {
        int id;
        cout << "Enter student ID to update: ";
        cin >> id;

        int index = findStudentIndex(id);
        if (index == -1) {
            cout << "Student not found.\n";
            return;
        }

        cout << "Enter new name: ";
        getline(cin >> ws, students[index].name);
        cout << "Enter new age: ";
        cin >> students[index].age;
        cout << "Enter new course: ";
        getline(cin >> ws, students[index].course);

        saveToFile();
        cout << "Student updated successfully.\n";
    }

    void deleteStudent() {
        int id;
        cout << "Enter student ID to delete: ";
        cin >> id;

        int index = findStudentIndex(id);
        if (index == -1) {
            cout << "Student not found.\n";
            return;
        }

        students.erase(students.begin() + index);
        saveToFile();
        cout << "Student deleted successfully.\n";
    }

    void run() {
        int choice;
        do {
            cout << "\n===== STUDENT MANAGEMENT SYSTEM =====\n";
            cout << "1. Add Student\n";
            cout << "2. View All Students\n";
            cout << "3. Search Student\n";
            cout << "4. Update Student\n";
            cout << "5. Delete Student\n";
            cout << "0. Exit\n";
            cout << "Enter your choice: ";

            if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Please enter a valid number.\n";
                continue;
            }

            switch (choice) {
                case 1: addStudent(); break;
                case 2: viewStudents(); break;
                case 3: searchStudent(); break;
                case 4: updateStudent(); break;
                case 5: deleteStudent(); break;
                case 0: cout << "Thank you for using the system.\n"; break;
                default: cout << "Invalid choice. Try again.\n";
            }
        } while (choice != 0);
    }
};

int main() {
    StudentManagementSystem system;
    system.run();
    return 0;
}
