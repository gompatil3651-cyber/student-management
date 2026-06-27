#include "Authentication.h"

Authentication::Authentication() 
    : adminUser("System Administrator", 35, "Male", "admin@university.edu", "+15550199", "Main Campus Admin Office", "admin", "admin123") {}

bool Authentication::loginAdmin(const std::string& username, const std::string& password) {
    if (adminUser.getUsername() == username) {
        return adminUser.checkPassword(password);
    }
    return false;
}

bool Authentication::loginStudent(int studentId, const std::vector<Student>& students, Student& loggedInStudent) {
    for (const auto& student : students) {
        if (student.getID() == studentId) {
            loggedInStudent = student;
            return true;
        }
    }
    return false;
}
