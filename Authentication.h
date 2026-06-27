#ifndef AUTHENTICATION_H
#define AUTHENTICATION_H

#include <string>
#include <vector>
#include "Person.h"
#include "Student.h"

class Authentication {
private:
    Admin adminUser;

public:
    Authentication();
    
    // Admin login verification
    bool loginAdmin(const std::string& username, const std::string& password);
    
    // Student login verification via Student ID (Roll number)
    bool loginStudent(int studentId, const std::vector<Student>& students, Student& loggedInStudent);
};

#endif // AUTHENTICATION_H
