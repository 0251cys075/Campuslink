#ifndef STUDENT_MANAGER_H
#define STUDENT_MANAGER_H

#include <vector>
#include <string>
#include "Student.h"

class StudentManager {
private:
    std::vector<Student> students;
    std::string filename;

    // Helper to find the index of a student by ID. Returns -1 if not found.
    int findIndexById(const std::string& id) const;

public:
    // Constructor
    StudentManager(const std::string& dbFilename = "students.csv");

    // File I/O operations
    bool loadFromFile();
    bool saveToFile() const;

    // CRUD operations
    bool addStudent(const Student& s);
    bool updateStudent(const std::string& id, const Student& updatedS);
    bool deleteStudent(const std::string& id);

    // Query operations
    bool getStudentById(const std::string& id, Student& outStudent) const;
    std::vector<Student> searchByName(const std::string& nameQuery) const;
    const std::vector<Student>& getAllStudents() const;

    // Utility operations
    bool idExists(const std::string& id) const;
    void clearAll();
};

#endif // STUDENT_MANAGER_H
