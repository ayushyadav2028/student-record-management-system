/*
    STUDENT RECORD MANAGEMENT SYSTEM
    ---------------------------------
    Single file version (main.cpp) - Basic / Easy level code.
    Everything (Login, Student CRUD, Search, Sort, Stack, Queue,
    Linked List) is written in plain functions and structs -
    no classes, no templates, no multiple files.

    DSA concepts used:
    1. Array (Dynamic Array using vector)   -> stores all students
    2. Stack (array based)                  -> undo last delete
    3. Queue (array based)                  -> pending admission requests
    4. Linear Search                        -> search by roll no
    5. Binary Search                        -> search by roll no (sorted)
    6. Bubble Sort                          -> sort by roll no
    7. Quick Sort                           -> sort by name / by average marks
*/

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <limits>
using namespace std;

const int NUM_SUBJECTS = 5;   // fixed size array of marks -> DSA: Array
const int MAX_SIZE = 100;     // size for our simple array based Stack/Queue

// ==============================================================
//                       STUDENT  (Array)
// ==============================================================

struct Student {
    int rollNo;
    string name;
    int age;
    string department;
    int semester;
    float marks[NUM_SUBJECTS];   // Array of marks
    float attendance;
};

vector<Student> students;   // Dynamic Array of all students (DSA: Array)

float averageMarks(const Student &s) {
    float sum = 0;
    for (int i = 0; i < NUM_SUBJECTS; i++) sum += s.marks[i];
    return sum / NUM_SUBJECTS;
}

char grade(const Student &s) {
    float avg = averageMarks(s);
    if (avg >= 90) return 'A';
    if (avg >= 75) return 'B';
    if (avg >= 60) return 'C';
    if (avg >= 40) return 'D';
    return 'F';
}

void inputStudent(Student &s) {
    cout << "Enter Roll No: ";
    cin >> s.rollNo;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Name: ";
    getline(cin, s.name);

    cout << "Enter Age: ";
    cin >> s.age;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Department: ";
    getline(cin, s.department);

    cout << "Enter Semester: ";
    cin >> s.semester;

    for (int i = 0; i < NUM_SUBJECTS; i++) {
        cout << "Enter marks for Subject " << (i + 1) << " (out of 100): ";
        cin >> s.marks[i];
    }

    cout << "Enter Attendance Percentage: ";
    cin >> s.attendance;
}

void displayStudent(const Student &s) {
    cout << "----------------------------------------------------\n";
    cout << "Roll No     : " << s.rollNo << "\n";
    cout << "Name        : " << s.name << "\n";
    cout << "Age         : " << s.age << "\n";
    cout << "Department  : " << s.department << "\n";
    cout << "Semester    : " << s.semester << "\n";
    cout << "Marks       : ";
    for (int i = 0; i < NUM_SUBJECTS; i++) cout << s.marks[i] << " ";
    cout << "\n";
    cout << "Average     : " << averageMarks(s) << "\n";
    cout << "Grade       : " << grade(s) << "\n";
    cout << "Attendance  : " << s.attendance << "%\n";
    cout << "----------------------------------------------------\n";
}

// ---------------- simple text file persistence ----------------
// Each student is saved on one line, fields separated by '|'

const string STUDENT_FILE = "students.txt";

void saveStudentsToFile() {
    ofstream out(STUDENT_FILE);
    for (auto &s : students) {
        out << s.rollNo << "|" << s.name << "|" << s.age << "|" << s.department
            << "|" << s.semester << "|";
        for (int i = 0; i < NUM_SUBJECTS; i++) out << s.marks[i] << ",";
        out << "|" << s.attendance << "\n";
    }
}

void loadStudentsFromFile() {
    ifstream in(STUDENT_FILE);
    if (!in) return;

    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        Student s;
        string field;

        getline(ss, field, '|'); s.rollNo = stoi(field);
        getline(ss, s.name, '|');
        getline(ss, field, '|'); s.age = stoi(field);
        getline(ss, s.department, '|');
        getline(ss, field, '|'); s.semester = stoi(field);

        getline(ss, field, '|');           // marks block "m1,m2,m3,m4,m5,"
        stringstream ms(field);
        string markStr;
        for (int i = 0; i < NUM_SUBJECTS; i++) {
            getline(ms, markStr, ',');
            s.marks[i] = markStr.empty() ? 0 : stof(markStr);
        }

        getline(ss, field, '|'); s.attendance = field.empty() ? 0 : stof(field);

        students.push_back(s);
    }
}

// ==============================================================
//                DSA: SEARCHING (Linear + Binary)
// ==============================================================

// Linear Search - O(n) - works on unsorted data
int linearSearchByRoll(int rollNo) {
    for (int i = 0; i < (int)students.size(); i++) {
        if (students[i].rollNo == rollNo) return i;
    }
    return -1;
}

// Binary Search - O(log n) - needs data sorted by roll no first
int binarySearchByRoll(int rollNo) {
    vector<Student> temp = students;

    // simple bubble sort on the copy so original order is not disturbed
    for (int i = 0; i < (int)temp.size() - 1; i++)
        for (int j = 0; j < (int)temp.size() - i - 1; j++)
            if (temp[j].rollNo > temp[j + 1].rollNo)
                swap(temp[j], temp[j + 1]);

    int low = 0, high = (int)temp.size() - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        if (temp[mid].rollNo == rollNo)
            return linearSearchByRoll(rollNo);   // map back to original index
        else if (temp[mid].rollNo < rollNo)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;
}

// ==============================================================
//                  DSA: SORTING (Bubble + Quick)
// ==============================================================

// Bubble Sort - O(n^2) - ascending by roll no
void bubbleSortByRoll() {
    int n = (int)students.size();
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - i - 1; j++) {
            if (students[j].rollNo > students[j + 1].rollNo) {
                swap(students[j], students[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

// Quick Sort - ascending by name
int partitionByName(int low, int high) {
    string pivot = students[high].name;
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (students[j].name <= pivot) {
            i++;
            swap(students[i], students[j]);
        }
    }
    swap(students[i + 1], students[high]);
    return i + 1;
}

void quickSortByName(int low, int high) {
    if (low < high) {
        int pi = partitionByName(low, high);
        quickSortByName(low, pi - 1);
        quickSortByName(pi + 1, high);
    }
}

// Quick Sort - descending by average marks (for ranking)
int partitionByAverage(int low, int high) {
    float pivot = averageMarks(students[high]);
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (averageMarks(students[j]) >= pivot) {
            i++;
            swap(students[i], students[j]);
        }
    }
    swap(students[i + 1], students[high]);
    return i + 1;
}

void quickSortByAverage(int low, int high) {
    if (low < high) {
        int pi = partitionByAverage(low, high);
        quickSortByAverage(low, pi - 1);
        quickSortByAverage(pi + 1, high);
    }
}

// ==============================================================
//                DSA: STACK (Undo Last Delete)
// ==============================================================
// Simple array based stack

Student undoStack[MAX_SIZE];
int stackTop = -1;

void stackPush(Student s) {
    if (stackTop >= MAX_SIZE - 1) {
        cout << "Undo stack is full, cannot store more.\n";
        return;
    }
    undoStack[++stackTop] = s;
}

bool stackIsEmpty() {
    return stackTop == -1;
}

Student stackPop() {
    return undoStack[stackTop--];
}

// ==============================================================
//           DSA: QUEUE (Pending Admission Requests)
// ==============================================================
// Simple array based queue

struct AdmissionRequest {
    int rollNo;
    string name;
    string department;
};

AdmissionRequest requestQueue[MAX_SIZE];
int queueFront = 0, queueRear = -1, queueCount = 0;

void queueEnqueue(AdmissionRequest r) {
    if (queueCount >= MAX_SIZE) {
        cout << "Request queue is full.\n";
        return;
    }
    queueRear = (queueRear + 1) % MAX_SIZE;
    requestQueue[queueRear] = r;
    queueCount++;
}

bool queueIsEmpty() {
    return queueCount == 0;
}

AdmissionRequest queueDequeue() {
    AdmissionRequest r = requestQueue[queueFront];
    queueFront = (queueFront + 1) % MAX_SIZE;
    queueCount--;
    return r;
}

void queueListAll() {
    if (queueIsEmpty()) {
        cout << "No pending admission requests.\n";
        return;
    }
    cout << "Pending Admission Requests (FIFO order):\n";
    int idx = queueFront;
    for (int i = 0; i < queueCount; i++) {
        cout << (i + 1) << ". Roll " << requestQueue[idx].rollNo << " - "
             << requestQueue[idx].name << " (" << requestQueue[idx].department << ")\n";
        idx = (idx + 1) % MAX_SIZE;
    }
}

// ---------------- persistence for admission request queue ----------------
// NEW: without this, requests only lived in RAM and vanished the moment
// the student portal session ended - so admin never saw them.

const string REQUEST_FILE = "requests.txt";

void saveRequestsToFile() {
    ofstream out(REQUEST_FILE);
    int idx = queueFront;
    for (int i = 0; i < queueCount; i++) {
        out << requestQueue[idx].rollNo << "|" << requestQueue[idx].name << "|"
            << requestQueue[idx].department << "\n";
        idx = (idx + 1) % MAX_SIZE;
    }
}

void loadRequestsFromFile() {
    ifstream in(REQUEST_FILE);
    if (!in) return;

    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        AdmissionRequest r;
        string field;
        getline(ss, field, '|'); r.rollNo = stoi(field);
        getline(ss, r.name, '|');
        getline(ss, r.department, '|');
        queueEnqueue(r);
    }
}

// ==============================================================
//                  REPORTING / STATISTICS
// ==============================================================

void displayAllStudents() {
    if (students.empty()) {
        cout << "No records found.\n";
        return;
    }
    for (auto &s : students) displayStudent(s);
}

void displayTopper() {
    if (students.empty()) {
        cout << "No records found.\n";
        return;
    }
    int bestIdx = 0;
    for (int i = 1; i < (int)students.size(); i++) {
        if (averageMarks(students[i]) > averageMarks(students[bestIdx])) bestIdx = i;
    }
    cout << "Class Topper:\n";
    displayStudent(students[bestIdx]);
}

float classAverage() {
    if (students.empty()) return 0;
    float sum = 0;
    for (auto &s : students) sum += averageMarks(s);
    return sum / students.size();
}

// ==============================================================
//                    LOGIN / AUTHENTICATION
// ==============================================================

struct User {
    string username;
    string password;
    string role;   // "ADMIN" or "STUDENT"
};

vector<User> users;
const string USER_FILE = "users.txt";

void loadUsers() {
    ifstream in(USER_FILE);
    if (!in) return;

    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        User u;
        getline(ss, u.username, '|');
        getline(ss, u.password, '|');
        getline(ss, u.role, '|');
        users.push_back(u);
    }
}

void saveUser(const User &u) {
    ofstream out(USER_FILE, ios::app);
    out << u.username << "|" << u.password << "|" << u.role << "\n";
}

void ensureDefaultAdmin() {
    for (auto &u : users) {
        if (u.username == "admin") return;
    }
    User admin = {"admin", "admin123", "ADMIN"};
    users.push_back(admin);
    saveUser(admin);
    cout << "[Setup] Default admin created -> username: admin, password: admin123\n";
    cout << "[Setup] Please change this password after first login.\n";
}

// returns "ADMIN" / "STUDENT" / "" (not found)
string login(const string &username, const string &password) {
    for (auto &u : users) {
        if (u.username == username && u.password == password) return u.role;
    }
    return "";
}

// ==============================================================
//                     CONSOLE UI HELPERS
// ==============================================================

void printHeader(const string &title) {
    cout << "\n======================================================\n";
    cout << "   " << title << "\n";
    cout << "======================================================\n";
}

int readIntChoice() {
    int choice;
    while (!(cin >> choice)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input, enter a number: ";
    }
    return choice;
}

void pause() {
    cout << "\nPress Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

// ==============================================================
//                        ADMIN MENU (15 options)
// ==============================================================

void adminMenu() {
    bool running = true;
    while (running) {
        printHeader("ADMIN DASHBOARD");
        cout << "1. Add Student Record\n";
        cout << "2. Display All Records\n";
        cout << "3. Search Student (Linear Search)\n";
        cout << "4. Search Student (Binary Search)\n";
        cout << "5. Update Student Record\n";
        cout << "6. Delete Student Record\n";
        cout << "7. Undo Last Delete\n";
        cout << "8. Sort by Roll No (Bubble Sort)\n";
        cout << "9. Sort by Name (Quick Sort)\n";
        cout << "10. Rank by Average Marks (Quick Sort Desc)\n";
        cout << "11. Show Class Topper\n";
        cout << "12. Show Class Average\n";
        cout << "13. View Pending Admission Requests (Queue)\n";
        cout << "14. Approve Next Admission Request\n";
        cout << "15. Logout\n";
        cout << "Enter choice: ";

        int choice = readIntChoice();

        switch (choice) {
            case 1: {
                Student s;
                inputStudent(s);
                students.push_back(s);
                saveStudentsToFile();
                cout << "Student record added and saved.\n";
                break;
            }
            case 2:
                printHeader("ALL STUDENT RECORDS (" + to_string(students.size()) + ")");
                displayAllStudents();
                break;
            case 3: {
                cout << "Enter Roll No to search: ";
                int roll = readIntChoice();
                int idx = linearSearchByRoll(roll);
                if (idx == -1) cout << "Record not found.\n";
                else displayStudent(students[idx]);
                break;
            }
            case 4: {
                cout << "Enter Roll No to search: ";
                int roll = readIntChoice();
                int idx = binarySearchByRoll(roll);
                if (idx == -1) cout << "Record not found.\n";
                else displayStudent(students[idx]);
                break;
            }
            case 5: {
                cout << "Enter Roll No to update: ";
                int roll = readIntChoice();
                int idx = linearSearchByRoll(roll);
                if (idx == -1) {
                    cout << "Record not found.\n";
                } else {
                    cout << "Enter new details:\n";
                    Student updated;
                    inputStudent(updated);
                    updated.rollNo = roll;   // keep roll no fixed
                    students[idx] = updated;
                    saveStudentsToFile();
                    cout << "Record updated.\n";
                }
                break;
            }
            case 6: {
                cout << "Enter Roll No to delete: ";
                int roll = readIntChoice();
                int idx = linearSearchByRoll(roll);
                if (idx == -1) {
                    cout << "Record not found.\n";
                } else {
                    stackPush(students[idx]);       // push onto stack before removing
                    students.erase(students.begin() + idx);
                    saveStudentsToFile();
                    cout << "Record deleted (can be undone).\n";
                }
                break;
            }
            case 7:
                if (stackIsEmpty()) {
                    cout << "Nothing to undo.\n";
                } else {
                    students.push_back(stackPop());
                    saveStudentsToFile();
                    cout << "Last deleted record restored.\n";
                }
                break;
            case 8:
                bubbleSortByRoll();
                saveStudentsToFile();
                cout << "Sorted by Roll No.\n";
                displayAllStudents();
                break;
            case 9:
                if (!students.empty()) quickSortByName(0, (int)students.size() - 1);
                saveStudentsToFile();
                cout << "Sorted by Name.\n";
                displayAllStudents();
                break;
            case 10:
                if (!students.empty()) quickSortByAverage(0, (int)students.size() - 1);
                saveStudentsToFile();
                cout << "Ranked by Average Marks (highest first).\n";
                displayAllStudents();
                break;
            case 11:
                displayTopper();
                break;
            case 12:
                cout << "Class Average: " << classAverage() << "\n";
                break;
            case 13:
                queueListAll();
                break;
            case 14: {
                if (queueIsEmpty()) {
                    cout << "No pending requests.\n";
                } else {
                    AdmissionRequest r = queueDequeue();
                    saveRequestsToFile();
                    cout << "Approved: Roll " << r.rollNo << " - " << r.name
                         << " (" << r.department << ")\n";
                }
                break;
            }
            case 15:
                running = false;
                break;
            default:
                cout << "Invalid choice.\n";
        }
        if (running) pause();
    }
}

// ==============================================================
//                  STUDENT (SELF SERVICE) MENU
// ==============================================================

void studentMenu() {
    bool running = true;
    while (running) {
        printHeader("STUDENT PORTAL");
        cout << "1. View My Record (by Roll No)\n";
        cout << "2. Submit New Admission Request\n";
        cout << "3. Logout\n";
        cout << "Enter choice: ";

        int choice = readIntChoice();
        switch (choice) {
            case 1: {
                cout << "Enter your Roll No: ";
                int roll = readIntChoice();
                int idx = linearSearchByRoll(roll);
                if (idx == -1) cout << "Record not found.\n";
                else displayStudent(students[idx]);
                break;
            }
            case 2: {
                AdmissionRequest r;
                cout << "Enter Roll No: ";
                r.rollNo = readIntChoice();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Enter Name: ";
                getline(cin, r.name);
                cout << "Enter Department: ";
                getline(cin, r.department);
                queueEnqueue(r);
                saveRequestsToFile();
                cout << "Request submitted. An admin will review it soon.\n";
                break;
            }
            case 3:
                running = false;
                break;
            default:
                cout << "Invalid choice.\n";
        }
        if (running) pause();
    }
}

// ==============================================================
//                            MAIN
// ==============================================================

int main() {
    loadUsers();
    ensureDefaultAdmin();
    loadStudentsFromFile();
    loadRequestsFromFile();

    printHeader("STUDENT RECORD MANAGEMENT SYSTEM");
    cout << "Welcome! Please log in to continue.\n";

    int attempts = 0;
    while (attempts < 3) {
        string username, password;
        cout << "\nUsername: ";
        cin >> username;
        cout << "Password: ";
        cin >> password;

        string role = login(username, password);
        if (role == "ADMIN") {
            cout << "\nLogin successful. Welcome, Admin!\n";
            adminMenu();
            break;
        } else if (role == "STUDENT") {
            cout << "\nLogin successful. Welcome, " << username << "!\n";
            studentMenu();
            break;
        } else {
            attempts++;
            cout << "Invalid username or password. Attempts left: " << (3 - attempts) << "\n";
        }
    }

    if (attempts >= 3) {
        cout << "Too many failed attempts. Exiting.\n";
        return 1;
    }

    cout << "\nGoodbye!\n";
    return 0;
}
