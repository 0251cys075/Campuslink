# CampusLink - Student Management System

CampusLink is a robust, console-based Student Management System developed in C++. It offers efficient, menu-driven operations for managing student records (CRUD operations) with persistent file-based storage using a flat CSV structure. It is designed to be highly resilient against invalid keyboard inputs.

## 🚀 Features

- **Add Student Record**: Creates new student entries with validation (ensures unique IDs, verifies ages between 15-100, and GPAs between 0.00-4.00).
- **Display Records**: Renders all stored student records in a clean, column-aligned tabular layout.
- **Search Records**: 
  - Search by Student ID.
  - Search by Student Name (case-insensitive, partial-match query).
- **Update Student Record**: Modifies specific details of a student by ID, allowing the user to press `Enter` to keep existing values or input new ones.
- **Delete Student Record**: Deletes records from memory and files after prompting for confirmation.
- **Persistent Data Store**: Reads records from `students.csv` automatically on launch and saves updates immediately.
- **Error-Resistant CLI**: Captures stream errors when users enter text instead of numbers (e.g. for menu choices, GPA, or age), prompting them gracefully without crashing or entering infinite loops.

---

## 🛠️ Tech Stack & Requirements

- **Language**: C++ (C++11 or higher)
- **Compiler**: `g++` (MinGW for Windows)
- **Editor / IDE**: VS Code (optional, configuration included)

---

## 💻 How to Compile and Run

### 1. Manual Compilation via Command Line
Open your terminal (PowerShell, Command Prompt, or bash) in the project directory and run:

```bash
g++ -std=c++11 main.cpp StudentManager.cpp -o CampusLink.exe
```

Run the compiled executable:
- **Windows**:
  ```powershell
  .\CampusLink.exe
  ```
- **Linux / macOS**:
  ```bash
  ./CampusLink
  ```

### 2. Building via VS Code
If you open this directory in VS Code:
1. Ensure the **C/C++ Extension** by Microsoft is installed.
2. Press `Ctrl + Shift + B` (Windows) or `Cmd + Shift + B` (macOS) to run the configured build task.
3. Open a terminal inside VS Code and execute `.\CampusLink.exe`.

---

## 📊 File Format (`students.csv`)
Records are automatically saved to `students.csv` in the root folder. The format uses standard comma separation:
```csv
S1001,John R. Doe,21,Computer Science,3.95
```
It supports quote-escaping for strings containing commas or quotation marks to prevent database corruption.

---

## 🔍 Sample Execution Walkthrough

```text
==================================================
            CAMPUSLINK MANAGEMENT SYSTEM          
             Student Records Database             
==================================================
1. Add Student Record
2. Display All Students
3. Search Student
4. Update Student Record
5. Delete Student Record
6. Exit
--------------------------------------------------
Enter your choice (1-6): 2

>>> DISPLAY ALL STUDENTS <<<

ID        Name                     Age     Course                   GPA   
--------------------------------------------------------------------------
S1001     John R. Doe              21      Computer Science         3.95  
--------------------------------------------------------------------------
Total Records: 1
```
