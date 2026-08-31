# 🎓 Student Record Management System (C++)

A comprehensive, console-based **Student Record Management System** built in C++ without external libraries. The project demonstrates core **Data Structures and Algorithms (DSA)** concepts like Custom Stacks, Queues, Sorting, Searching, and File Handling.

---

## 📌 Features

- **Role-Based Authentication**: Secure login system with `ADMIN` and `STUDENT` roles.
- **Student CRUD Operations**: Add, update, delete, and view student records.
- **Undo Delete Mechanism**: Restores accidentally deleted student records using an array-based **Stack** (LIFO).
- **Admission Request Queue**: Handles pending student requests using a circular **Queue** (FIFO).
- **Persistent Storage**: Saves records, admission requests, and credentials to flat text files (`students.txt`, `requests.txt`, `users.txt`).
- **Academic Analytics**: Calculates average marks, grades, class averages, and highlights the class topper.

---

## 🧠 Data Structures & Algorithms Used

| Feature / Operation | Algorithm / Data Structure | Time Complexity |
| :--- | :--- | :--- |
| **Record Storage** | Dynamic Array (`std::vector`) | $O(1)$ amortized insert |
| **Undo Delete** | Array-based Stack | $O(1)$ push / pop |
| **Admission System** | Circular Array-based Queue | $O(1)$ enqueue / dequeue |
| **Search by Roll No** | Linear Search | $O(n)$ |
| **Search (Sorted)** | Binary Search | $O(\log n)$ |
| **Sort by Roll No** | Bubble Sort | $O(n^2)$ |
| **Sort by Name / Rank**| Quick Sort | $O(n \log n)$ average |

---

## 🛠️ Getting Started

### Prerequisites
- C++ Compiler supporting C++11 or higher (`g++`, `clang++`, or MSVC).

### Compilation & Execution

1. **Clone the repository:**
   ```bash
   git clone [https://github.com/ayushyadav2028/student-record-management-system.git](https://github.com/ayushyadav2028/student-record-management-system.git)
   cd student-record-management-system
