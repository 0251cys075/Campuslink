#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>
#include <cstdlib>
#include <limits>
#include "StudentManager.h"

// Helper function to clear the screen
void clearScreen() {
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif
}

// Helper function to pause until user presses Enter
void pauseConsole() {
    std::cout << "\nPress Enter to continue...";
    std::string dummy;
    std::getline(std::cin, dummy);
}

// Robustly read a string. If allowEmpty is false, will loop until non-empty
std::string readString(const std::string& prompt, bool allowEmpty = false) {
    std::string line;
    while (true) {
        std::cout << prompt;
        if (!std::getline(std::cin, line)) {
            continue;
        }
        if (!allowEmpty && line.empty()) {
            std::cout << "Error: Input cannot be empty. Please try again.\n";
            continue;
        }
        return line;
    }
}

// Robustly read an integer from console within a min/max range
int readInteger(const std::string& prompt, int minVal, int maxVal) {
    std::string line;
    while (true) {
        std::cout << prompt;
        if (!std::getline(std::cin, line)) {
            continue;
        }
        std::stringstream ss(line);
        int value;
        char extra;
        if (ss >> value && !(ss >> extra)) {
            if (value >= minVal && value <= maxVal) {
                return value;
            }
            std::cout << "Error: Input out of range [" << minVal << " to " << maxVal << "]. Please try again.\n";
        } else {
            std::cout << "Error: Invalid numeric input. Please try again.\n";
        }
    }
}

// Robustly read a double (for GPA) within a range
double readDouble(const std::string& prompt, double minVal, double maxVal) {
    std::string line;
    while (true) {
        std::cout << prompt;
        if (!std::getline(std::cin, line)) {
            continue;
        }
        std::stringstream ss(line);
        double value;
        char extra;
        if (ss >> value && !(ss >> extra)) {
            if (value >= minVal && value <= maxVal) {
                return value;
            }
            std::cout << "Error: Input out of range [" << std::fixed << std::setprecision(2) << minVal << " to " << maxVal << "]. Please try again.\n";
        } else {
            std::cout << "Error: Invalid decimal number. Please try again.\n";
        }
    }
}

// Robustly read student ID with space checks and optional existence validation
std::string readId(const std::string& prompt, bool validateExistence, const StudentManager& manager, bool shouldExist) {
    while (true) {
        std::string id = readString(prompt, false);
        if (id.find(' ') != std::string::npos) {
            std::cout << "Error: Student ID cannot contain spaces. Please try again.\n";
            continue;
        }
        if (validateExistence) {
            bool exists = manager.idExists(id);
            if (shouldExist && !exists) {
                std::cout << "Error: Student ID '" << id << "' does not exist. Please try again.\n";
                continue;
            } else if (!shouldExist && exists) {
                std::cout << "Error: Student ID '" << id << "' already exists. Please try again.\n";
                continue;
            }
        }
        return id;
    }
}

// Display table header
void printTableHeader() {
    std::cout << std::left 
              << std::setw(10) << "ID" 
              << std::setw(25) << "Name" 
              << std::setw(8) << "Age" 
              << std::setw(25) << "Course" 
              << std::setw(6) << "GPA" 
              << "\n";
    std::cout << std::string(74, '-') << "\n";
}

int main() {
    StudentManager manager("students.csv");
    int choice = 0;

    while (true) {
        clearScreen();
        std::cout << "==================================================\n";
        std::cout << "            CAMPUSLINK MANAGEMENT SYSTEM          \n";
        std::cout << "             Student Records Database             \n";
        std::cout << "==================================================\n";
        std::cout << "1. Add Student Record\n";
        std::cout << "2. Display All Students\n";
        std::cout << "3. Search Student\n";
        std::cout << "4. Update Student Record\n";
        std::cout << "5. Delete Student Record\n";
        std::cout << "6. Exit\n";
        std::cout << "--------------------------------------------------\n";
        
        choice = readInteger("Enter your choice (1-6): ", 1, 6);

        switch (choice) {
            case 1: { // Add Record
                clearScreen();
                std::cout << ">>> ADD NEW STUDENT RECORD <<<\n\n";
                
                std::string id = readId("Enter Student ID (e.g. S1001): ", true, manager, false);
                std::string name = readString("Enter Full Name: ", false);
                int age = readInteger("Enter Age (15-100): ", 15, 100);
                std::string course = readString("Enter Course/Department: ", false);
                double gpa = readDouble("Enter GPA (0.00 - 4.00): ", 0.0, 4.0);

                Student newStudent(id, name, age, course, gpa);
                if (manager.addStudent(newStudent)) {
                    std::cout << "\nSuccess: Student record added successfully!\n";
                } else {
                    std::cout << "\nError: Failed to save the student record.\n";
                }
                pauseConsole();
                break;
            }
            case 2: { // Display Records
                clearScreen();
                std::cout << ">>> DISPLAY ALL STUDENTS <<<\n\n";
                
                const auto& list = manager.getAllStudents();
                if (list.empty()) {
                    std::cout << "No student records found.\n";
                } else {
                    printTableHeader();
                    for (const auto& s : list) {
                        s.display();
                    }
                    std::cout << std::string(74, '-') << "\n";
                    std::cout << "Total Records: " << list.size() << "\n";
                }
                pauseConsole();
                break;
            }
            case 3: { // Search Record
                clearScreen();
                std::cout << ">>> SEARCH STUDENT RECORD <<<\n\n";
                std::cout << "1. Search by ID\n";
                std::cout << "2. Search by Name (Partial/Case-Insensitive)\n";
                int searchChoice = readInteger("Enter selection (1-2): ", 1, 2);

                if (searchChoice == 1) {
                    std::string searchId = readString("\nEnter Student ID to search: ", false);
                    Student s;
                    if (manager.getStudentById(searchId, s)) {
                        std::cout << "\nStudent Found:\n";
                        printTableHeader();
                        s.display();
                        std::cout << std::string(74, '-') << "\n";
                    } else {
                        std::cout << "\nError: Student with ID '" << searchId << "' not found.\n";
                    }
                } else {
                    std::string query = readString("\nEnter Name/Keyword to search: ", false);
                    std::vector<Student> results = manager.searchByName(query);
                    if (results.empty()) {
                        std::cout << "\nError: No students matching '" << query << "' found.\n";
                    } else {
                        std::cout << "\nFound " << results.size() << " student(s):\n";
                        printTableHeader();
                        for (const auto& s : results) {
                            s.display();
                        }
                        std::cout << std::string(74, '-') << "\n";
                    }
                }
                pauseConsole();
                break;
            }
            case 4: { // Update Record
                clearScreen();
                std::cout << ">>> UPDATE STUDENT RECORD <<<\n\n";
                
                std::string id = readId("Enter Student ID to update: ", true, manager, true);
                
                Student current;
                manager.getStudentById(id, current);

                std::cout << "\nCurrent Details:\n";
                printTableHeader();
                current.display();
                std::cout << std::string(74, '-') << "\n\n";

                // Read Name (Enter to keep current)
                std::string newName = readString("Enter new Name (press Enter to keep '" + current.name + "'): ", true);
                if (newName.empty()) {
                    newName = current.name;
                }

                // Read Age (Enter to keep current)
                int newAge;
                while (true) {
                    std::cout << "Enter new Age (current: " << current.age << ", press Enter to keep): ";
                    std::string line;
                    if (!std::getline(std::cin, line)) continue;
                    if (line.empty()) {
                        newAge = current.age;
                        break;
                    }
                    std::stringstream ss(line);
                    char extra;
                    if (ss >> newAge && !(ss >> extra)) {
                        if (newAge >= 15 && newAge <= 100) {
                            break;
                        }
                        std::cout << "Error: Age must be between 15 and 100.\n";
                    } else {
                        std::cout << "Error: Invalid numeric input.\n";
                    }
                }

                // Read Course (Enter to keep current)
                std::string newCourse = readString("Enter new Course (press Enter to keep '" + current.course + "'): ", true);
                if (newCourse.empty()) {
                    newCourse = current.course;
                }

                // Read GPA (Enter to keep current)
                double newGpa;
                while (true) {
                    std::cout << "Enter new GPA (current: " << std::fixed << std::setprecision(2) << current.gpa << ", press Enter to keep): ";
                    std::string line;
                    if (!std::getline(std::cin, line)) continue;
                    if (line.empty()) {
                        newGpa = current.gpa;
                        break;
                    }
                    std::stringstream ss(line);
                    char extra;
                    if (ss >> newGpa && !(ss >> extra)) {
                        if (newGpa >= 0.0 && newGpa <= 4.0) {
                            break;
                        }
                        std::cout << "Error: GPA must be between 0.00 and 4.00.\n";
                    } else {
                        std::cout << "Error: Invalid decimal input.\n";
                    }
                }

                Student updatedStudent(id, newName, newAge, newCourse, newGpa);
                if (manager.updateStudent(id, updatedStudent)) {
                    std::cout << "\nSuccess: Student record updated successfully!\n";
                } else {
                    std::cout << "\nError: Failed to save the updated record.\n";
                }
                pauseConsole();
                break;
            }
            case 5: { // Delete Record
                clearScreen();
                std::cout << ">>> DELETE STUDENT RECORD <<<\n\n";
                
                std::string id = readId("Enter Student ID to delete: ", true, manager, true);
                
                Student current;
                manager.getStudentById(id, current);

                std::cout << "\nDetails of record to be deleted:\n";
                printTableHeader();
                current.display();
                std::cout << std::string(74, '-') << "\n\n";

                std::string confirm = readString("Are you sure you want to delete this student record? (y/n): ", false);
                if (confirm == "y" || confirm == "Y") {
                    if (manager.deleteStudent(id)) {
                        std::cout << "\nSuccess: Student record deleted successfully!\n";
                    } else {
                        std::cout << "\nError: Failed to delete the record.\n";
                    }
                } else {
                    std::cout << "\nOperation cancelled. Student record was not deleted.\n";
                }
                pauseConsole();
                break;
            }
            case 6: { // Exit
                clearScreen();
                std::cout << "==================================================\n";
                std::cout << "       Thank you for using CampusLink!            \n";
                std::cout << "              Goodbye!                            \n";
                std::cout << "==================================================\n";
                return 0;
            }
        }
    }
    return 0;
}
