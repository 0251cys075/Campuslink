#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include <sstream>
#include <iostream>
#include <iomanip>

class Student {
public:
    std::string id;
    std::string name;
    int age;
    std::string course;
    double gpa;

    // Constructors
    Student() : id(""), name(""), age(0), course(""), gpa(0.0) {}
    
    Student(std::string id, std::string name, int age, std::string course, double gpa)
        : id(id), name(name), age(age), course(course), gpa(gpa) {}

    // Convert student details to a single CSV row
    std::string toCSV() const {
        std::ostringstream ss;
        ss << escapeCSV(id) << "," 
           << escapeCSV(name) << "," 
           << age << "," 
           << escapeCSV(course) << "," 
           << std::fixed << std::setprecision(2) << gpa;
        return ss.str();
    }

    // Parse a CSV row to populate student details
    bool fromCSV(const std::string& line) {
        std::stringstream ss(line);
        std::string idStr, nameStr, ageStr, courseStr, gpaStr;

        if (!std::getline(ss, idStr, ',')) return false;
        if (!std::getline(ss, nameStr, ',')) return false;
        if (!std::getline(ss, ageStr, ',')) return false;
        if (!std::getline(ss, courseStr, ',')) return false;
        if (!std::getline(ss, gpaStr, ',')) return false;

        try {
            id = unescapeCSV(idStr);
            name = unescapeCSV(nameStr);
            age = std::stoi(ageStr);
            course = unescapeCSV(courseStr);
            gpa = std::stod(gpaStr);
        } catch (...) {
            return false; // Error parsing numbers
        }
        return true;
    }

    // Display student details in a clean, aligned format
    void display() const {
        std::cout << std::left 
                  << std::setw(10) << id 
                  << std::setw(25) << name 
                  << std::setw(8) << age 
                  << std::setw(25) << course 
                  << std::fixed << std::setprecision(2) << std::setw(6) << gpa 
                  << std::endl;
    }

private:
    // Simple helper functions to handle commas in fields by wrapping/unwrapping double quotes
    std::string escapeCSV(const std::string& field) const {
        if (field.find(',') != std::string::npos || field.find('"') != std::string::npos) {
            std::string escaped = "\"";
            for (char c : field) {
                if (c == '"') escaped += "\"\""; // escape quote
                else escaped += c;
            }
            escaped += "\"";
            return escaped;
        }
        return field;
    }

    std::string unescapeCSV(const std::string& field) const {
        if (field.size() >= 2 && field.front() == '"' && field.back() == '"') {
            std::string unescaped = "";
            for (size_t i = 1; i < field.size() - 1; ++i) {
                if (field[i] == '"' && i + 1 < field.size() - 1 && field[i+1] == '"') {
                    unescaped += '"';
                    ++i; // skip next quote
                } else {
                    unescaped += field[i];
                }
            }
            return unescaped;
        }
        return field;
    }
};

#endif // STUDENT_H
