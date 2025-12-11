#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;

// ---------------------------
// Student Class (OOP)
// ---------------------------
class Student {
public:
    string name;
    int roll;
    float marks;

    Student() {}

    Student(string n, int r, float m) {
        name = n;
        roll = r;
        marks = m;
    }

    void display() const {
        cout << "Name: " << name 
             << " | Roll: " << roll 
             << " | Marks: " << marks << endl;
    }
};

// ---------------------------
// Database Manager
// ---------------------------
class StudentDatabase {
private:
    vector<Student> students;
    string filename;

public:
    StudentDatabase(string file) {
        filename = file;
        loadFromFile();
    }

    // Add student
    void addStudent() {
        string name;
        int roll;
        float marks;

        cout << "Enter Name: ";
        cin.ignore();
        getline(cin, name);

        cout << "Enter Roll: ";
        cin >> roll;

        cout << "Enter Marks: ";
        cin >> marks;

        students.push_back(Student(name, roll, marks));
        saveToFile();

        cout << "Student added successfully!\n";
    }

    // Show all students
    void showAll() {
        if (students.empty()) {
            cout << "No students found.\n";
            return;
        }

        cout << "\n----- Student List -----\n";
        for (Student s : students) {
            s.display();
        }
    }

    // Search student by roll
    void searchStudent() {
        int roll;
        cout << "Enter roll to search: ";
        cin >> roll;

        for (Student s : students) {
            if (s.roll == roll) {
                cout << "\nStudent found:\n";
                s.display();
                return;
            }
        }

        cout << "No student found with that roll.\n";
    }

    // Save students to file
    void saveToFile() {
        ofstream fout(filename);
        for (Student s : students) {
            fout << s.name << "," << s.roll << "," << s.marks << endl;
        }
        fout.close();
    }

    // Load students from file
    void loadFromFile() {
        ifstream fin(filename);
        if (!fin) return;

        students.clear();
        string line;

        while (getline(fin, line)) {
            if (line.empty()) continue;

            size_t p1 = line.find(',');
            size_t p2 = line.find(',', p1 + 1);

            string name = line.substr(0, p1);
            int roll = stoi(line.substr(p1 + 1, p2 - p1 - 1));
            float marks = stof(line.substr(p2 + 1));

            students.push_back(Student(name, roll, marks));
        }
        fin.close();
    }
};

// ---------------------------
// Main Menu
// ---------------------------
int main() {
    StudentDatabase db("students.txt");

    while (true) {
        cout << "\n===== Student Management System =====\n";
        cout << "1. Add Student\n";
        cout << "2. Show All Students\n";
        cout << "3. Search Student\n";
        cout << "4. Exit\n";
        cout << "Choose an option: ";

        int choice;
        cin >> choice;

        switch (choice) {
            case 1:
                db.addStudent();
                break;

            case 2:
                db.showAll();
                break;

            case 3:
                db.searchStudent();
                break;

            case 4:
                cout << "Exiting...\n";
                return 0;

            default:
                cout << "Invalid choice!\n";
        }
    }

    return 0;
}
