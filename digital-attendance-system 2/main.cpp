#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

// ================= STUDENT CLASS =================
class Student {
public:
    string name;
    string index;

    Student(string n, string i) {
        name = n;
        index = i;
    }
};

vector<Student> students;

// ================= LOAD STUDENTS =================
void loadStudents() {
    ifstream file("students.txt");
    string name, index;

    while (getline(file, name) && getline(file, index)) {
        students.push_back(Student(name, index));
    }
    file.close();
}

// ================= SAVE STUDENTS =================
void saveStudents() {
    ofstream file("students.txt");
    for (auto s : students) {
        file << s.name << endl;
        file << s.index << endl;
    }
    file.close();
}

// ================= REGISTER STUDENT =================
void registerStudent() {
    string name, index;
    cout << "Enter student name: ";
    cin.ignore();
    getline(cin, name);
    cout << "Enter index number: ";
    getline(cin, index);

    students.push_back(Student(name, index));
    saveStudents();

    cout << "Student registered successfully!\n";
}

// ================= VIEW STUDENTS =================
void viewStudents() {
    if (students.empty()) {
        cout << "No students registered.\n";
        return;
    }

    for (int i = 0; i < students.size(); i++) {
        cout << i + 1 << ". " << students[i].name
             << " (" << students[i].index << ")\n";
    }
}

// ================= SEARCH STUDENT =================
void searchStudent() {
    string index;
    cout << "Enter index to search: ";
    cin >> index;

    for (auto s : students) {
        if (s.index == index) {
            cout << "Found: " << s.name << endl;
            return;
        }
    }
    cout << "Student not found.\n";
}

// ================= MARK ATTENDANCE + SPREADSHEET =================
void markAttendance() {
    string session;
    cout << "Enter session name (e.g. EE201_2026_02_23): ";
    cin >> session;

    ofstream txtFile("session_" + session + ".txt");
    ofstream csvFile("session_" + session + ".csv");

    csvFile << "Name,Index,Status\n";

    for (auto s : students) {
        int choice;
        cout << "\n" << s.name << " (" << s.index << ")\n";
        cout << "1. Present  2. Absent  3. Late\n";
        cout << "Enter choice: ";
        cin >> choice;

        string status = "Absent";
        if (choice == 1) status = "Present";
        else if (choice == 3) status = "Late";

        txtFile << s.name << "," << s.index << "," << status << endl;
        csvFile << s.name << "," << s.index << "," << status << endl;
    }

    txtFile.close();
    csvFile.close();

    cout << "\nAttendance saved! Spreadsheet created (.csv)\n";
}

// ================= VIEW SESSION =================
void viewSession() {
    string session;
    cout << "Enter session name: ";
    cin >> session;

    ifstream file("session_" + session + ".txt");
    string line;

    int present = 0, absent = 0, late = 0;

    while (getline(file, line)) {
        cout << line << endl;

        if (line.find("Present") != string::npos) present++;
        else if (line.find("Late") != string::npos) late++;
        else absent++;
    }

    cout << "\nSummary:\n";
    cout << "Present: " << present << endl;
    cout << "Late: " << late << endl;
    cout << "Absent: " << absent << endl;

    file.close();
}

// ================= MAIN MENU =================
int main() {
    loadStudents();

    int choice;

    do {
        cout << "\n===== DIGITAL ATTENDANCE SYSTEM =====\n";
        cout << "1. Register Student\n";
        cout << "2. View Students\n";
        cout << "3. Search Student\n";
        cout << "4. Mark Attendance\n";
        cout << "5. View Session Report\n";
        cout << "0. Exit\n";
        cout << "Choose: ";
        cin >> choice;

        switch (choice) {
            case 1: registerStudent(); break;
            case 2: viewStudents(); break;
            case 3: searchStudent(); break;
            case 4: markAttendance(); break;
            case 5: viewSession(); break;
        }
    } while (choice != 0);

    return 0;
}