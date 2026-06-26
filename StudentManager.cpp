#include "StudentManager.h"
#include <fstream>
#include <algorithm>
#include <cctype>
#include <iostream>

// Helper to convert string to lowercase for case-insensitive comparisons
static std::string toLower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) {
        return static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    });
    return s;
}

StudentManager::StudentManager(const std::string& dbFilename) : filename(dbFilename) {
    loadFromFile();
}

bool StudentManager::loadFromFile() {
    students.clear();
    std::ifstream file(filename);
    if (!file.is_open()) {
        // If file doesn't exist, it's not an error; we just start with an empty database
        return true;
    }

    std::string line;
    while (std::getline(file, line)) {
        // Skip empty lines
        if (line.empty()) continue;

        Student s;
        if (s.fromCSV(line)) {
            students.push_back(s);
        }
    }
    file.close();
    return true;
}

bool StudentManager::saveToFile() const {
    std::ofstream file(filename, std::ios::trunc);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file '" << filename << "' for writing.\n";
        return false;
    }

    for (const auto& s : students) {
        file << s.toCSV() << "\n";
    }
    file.close();
    return true;
}

int StudentManager::findIndexById(const std::string& id) const {
    std::string lowerId = toLower(id);
    for (size_t i = 0; i < students.size(); ++i) {
        if (toLower(students[i].id) == lowerId) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

bool StudentManager::idExists(const std::string& id) const {
    return findIndexById(id) != -1;
}

bool StudentManager::addStudent(const Student& s) {
    if (idExists(s.id)) {
        return false; // Duplicate ID error
    }
    students.push_back(s);
    return saveToFile();
}

bool StudentManager::updateStudent(const std::string& id, const Student& updatedS) {
    int index = findIndexById(id);
    if (index == -1) {
        return false; // Student not found
    }
    
    // Ensure we do not change the ID if updatedS.id differs unless it doesn't collide
    if (toLower(id) != toLower(updatedS.id) && idExists(updatedS.id)) {
        return false; // New ID would create a duplicate collision
    }

    students[index] = updatedS;
    return saveToFile();
}

bool StudentManager::deleteStudent(const std::string& id) {
    int index = findIndexById(id);
    if (index == -1) {
        return false; // Not found
    }
    students.erase(students.begin() + index);
    return saveToFile();
}

bool StudentManager::getStudentById(const std::string& id, Student& outStudent) const {
    int index = findIndexById(id);
    if (index == -1) {
        return false;
    }
    outStudent = students[index];
    return true;
}

std::vector<Student> StudentManager::searchByName(const std::string& nameQuery) const {
    std::vector<Student> results;
    std::string lowerQuery = toLower(nameQuery);
    
    for (const auto& s : students) {
        if (toLower(s.name).find(lowerQuery) != std::string::npos) {
            results.push_back(s);
        }
    }
    return results;
}

const std::vector<Student>& StudentManager::getAllStudents() const {
    return students;
}

void StudentManager::clearAll() {
    students.clear();
    saveToFile();
}
