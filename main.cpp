#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include "StudentManager.h"
#include "Authentication.h"
#include "ReportGenerator.h"

// Helper functions for robust, validated console input
int readInt(int minVal = -9999999, int maxVal = 9999999) {
    int val;
    while (true) {
        if (std::cin >> val) {
            if (val >= minVal && val <= maxVal) {
                std::cin.ignore(10000, '\n'); // consume newline
                return val;
            }
            std::cout << "Value out of range (" << minVal << " to " << maxVal << "). Re-enter: ";
        } else {
            if (std::cin.eof()) {
                std::cout << "\nInput stream closed. Exiting...\n";
                exit(1);
            }
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid input. Please enter an integer: ";
        }
    }
}

float readFloat(float minVal = 0.0f, float maxVal = 100.0f) {
    float val;
    while (true) {
        if (std::cin >> val) {
            if (val >= minVal && val <= maxVal) {
                std::cin.ignore(10000, '\n');
                return val;
            }
            std::cout << "Value out of range (" << minVal << " to " << maxVal << "). Re-enter: ";
        } else {
            if (std::cin.eof()) {
                std::cout << "\nInput stream closed. Exiting...\n";
                exit(1);
            }
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid input. Please enter a number: ";
        }
    }
}

std::string readStringLine() {
    std::string str;
    while (true) {
        if (std::getline(std::cin, str)) {
            if (!str.empty()) {
                return str;
            }
        } else {
            if (std::cin.eof()) {
                std::cout << "\nInput stream closed. Exiting...\n";
                exit(1);
            }
            std::cin.clear();
        }
    }
}

// Function Declarations
void runAdminMenu(StudentManager& manager);
void runStudentMenu(StudentManager& manager, Student& loggedInStudent);
void addStudentUI(StudentManager& manager);
void updateStudentUI(StudentManager& manager);
void deleteStudentUI(StudentManager& manager);
void searchStudentUI(StudentManager& manager);
void sortStudentsUI(StudentManager& manager);
void generateReportsUI(StudentManager& manager);

int main() {
    StudentManager manager;
    Authentication auth;

    while (true) {
        std::cout << "\n==================================================\n";
        std::cout << "        STUDENT MANAGEMENT SYSTEM PORTAL          \n";
        std::cout << "==================================================\n";
        std::cout << "1. Login as Administrator\n";
        std::cout << "2. Login as Student\n";
        std::cout << "3. Exit System\n";
        std::cout << "--------------------------------------------------\n";
        std::cout << "Enter your choice (1-3): ";
        
        int choice = readInt(1, 3);
        if (choice == 3) {
            std::cout << "\nThank you for using Student Management System. Goodbye!\n";
            break;
        }

        if (choice == 1) {
            std::cout << "\n--- Administrator Login ---\n";
            std::cout << "Username: ";
            std::string username = readStringLine();
            std::cout << "Password: ";
            std::string password = readStringLine();

            if (auth.loginAdmin(username, password)) {
                std::cout << "\nLogin successful! Welcome, Admin.\n";
                runAdminMenu(manager);
            } else {
                std::cout << "\nInvalid username or password!\n";
            }
        } else if (choice == 2) {
            std::cout << "\n--- Student Login ---\n";
            std::cout << "Enter your Student ID (Roll Number): ";
            int studentId = readInt();

            Student loggedInStudent;
            if (auth.loginStudent(studentId, manager.getStudents(), loggedInStudent)) {
                std::cout << "\nLogin successful! Welcome, " << loggedInStudent.getName() << ".\n";
                runStudentMenu(manager, loggedInStudent);
            } else {
                std::cout << "\nStudent ID " << studentId << " not found in records!\n";
            }
        }
    }
    return 0;
}

void runAdminMenu(StudentManager& manager) {
    while (true) {
        std::cout << "\n==================================================\n";
        std::cout << "              ADMINISTRATOR DASHBOARD             \n";
        std::cout << "==================================================\n";
        std::cout << "1.  View Live Analytics Dashboard\n";
        std::cout << "2.  Add New Student Record\n";
        std::cout << "3.  Update Student Record\n";
        std::cout << "4.  Delete Student Record\n";
        std::cout << "5.  Search Student (O(1) Map / O(log n) Binary)\n";
        std::cout << "6.  List All Students\n";
        std::cout << "7.  Undo Last Deleted Student\n";
        std::cout << "8.  Sort Students (Merge Sort / Quick Sort)\n";
        std::cout << "9.  Generate Academic & Financial Reports\n";
        std::cout << "10. Database Backup / Restore Operations\n";
        std::cout << "11. Export Records to CSV Sheet\n";
        std::cout << "12. View Recent Operations log\n";
        std::cout << "13. Log out\n";
        std::cout << "--------------------------------------------------\n";
        std::cout << "Enter your choice (1-13): ";

        int choice = readInt(1, 13);
        if (choice == 13) {
            std::cout << "\nLogging out of Administrator session...\n";
            break;
        }

        switch (choice) {
            case 1:
                manager.displayDashboard();
                break;
            case 2:
                addStudentUI(manager);
                break;
            case 3:
                updateStudentUI(manager);
                break;
            case 4:
                deleteStudentUI(manager);
                break;
            case 5:
                searchStudentUI(manager);
                break;
            case 6: {
                const auto& list = manager.getStudents();
                if (list.empty()) {
                    std::cout << "\nNo student records found.\n";
                } else {
                    std::cout << "\nEnrolled Students List:\n";
                    std::cout << std::left << std::setw(10) << "ID" 
                              << std::setw(25) << "Name" 
                              << std::setw(20) << "Department" 
                              << std::setw(10) << "CGPA" 
                              << std::setw(15) << "Attendance" << "\n";
                    std::cout << "-----------------------------------------------------------------------\n";
                    for (const auto& s : list) {
                        std::cout << std::left << std::setw(10) << s.getID()
                                  << std::setw(25) << s.getName()
                                  << std::setw(20) << s.getDepartment()
                                  << std::fixed << std::setprecision(2) << std::setw(10) << s.getMarks().getCGPA()
                                  << std::setw(15) << (std::to_string(s.getAttendance().getAttendancePercentage()).substr(0, 5) + "%") << "\n";
                    }
                }
                break;
            }
            case 7:
                manager.undoDelete();
                break;
            case 8:
                sortStudentsUI(manager);
                break;
            case 9:
                generateReportsUI(manager);
                break;
            case 10: {
                std::cout << "\n--- Backup & Restore Database ---\n";
                std::cout << "1. Backup Database (backup.dat)\n";
                std::cout << "2. Restore Database from backup\n";
                std::cout << "Enter choice (1-2): ";
                int opt = readInt(1, 2);
                if (opt == 1) {
                    if (manager.backupData()) std::cout << "Backup created successfully!\n";
                    else std::cout << "Failed to create backup.\n";
                } else {
                    if (manager.restoreData()) std::cout << "Database restored successfully!\n";
                    else std::cout << "Failed to restore database.\n";
                }
                break;
            }
            case 11: {
                std::cout << "\nEnter export file path (default: students_export.csv): ";
                std::string path = readStringLine();
                if (manager.exportToCSV(path)) {
                    std::cout << "Exported successfully to " << path << "\n";
                } else {
                    std::cout << "Failed to export data.\n";
                }
                break;
            }
            case 12: {
                std::cout << "\n--- Recent Activity Log (Max 10) ---\n";
                auto logs = manager.getRecentActivities();
                if (logs.empty()) {
                    std::cout << "No logs in this session.\n";
                } else {
                    for (const auto& log : logs) {
                        std::cout << log << "\n";
                    }
                }
                break;
            }
            default:
                break;
        }
    }
}

void runStudentMenu(StudentManager& manager, Student& loggedInStudent) {
    while (true) {
        Student current;
        if (manager.findStudentByID(loggedInStudent.getID(), current)) {
            loggedInStudent = current;
        }

        std::cout << "\n==================================================\n";
        std::cout << "                 STUDENT DASHBOARD                \n";
        std::cout << "==================================================\n";
        std::cout << "1. View Complete Profile Details\n";
        std::cout << "2. View Academic Marks Sheet\n";
        std::cout << "3. View Attendance Record\n";
        std::cout << "4. View Fees & Balance Invoice\n";
        std::cout << "5. Log out\n";
        std::cout << "--------------------------------------------------\n";
        std::cout << "Enter your choice (1-5): ";

        int choice = readInt(1, 5);
        if (choice == 5) {
            std::cout << "\nLogging out of student session...\n";
            break;
        }

        switch (choice) {
            case 1:
                loggedInStudent.displayDetails();
                break;
            case 2:
                std::cout << "\n--- Academic Report Card ---\n";
                loggedInStudent.getMarks().display();
                break;
            case 3:
                std::cout << "\n--- Attendance Card ---\n";
                loggedInStudent.getAttendance().display();
                break;
            case 4:
                std::cout << "\n--- Fee Invoice details ---\n";
                loggedInStudent.getFees().display();
                break;
            default:
                break;
        }
    }
}

void addStudentUI(StudentManager& manager) {
    std::cout << "\n--- Add New Student Record ---\n";
    std::cout << "Enter Roll Number / Student ID: ";
    int id = readInt(1, 999999);

    Student check;
    if (manager.findStudentByID(id, check)) {
        std::cout << "Error: Student ID " << id << " already exists!\n";
        return;
    }

    std::cout << "Enter Student Full Name: ";
    std::string name = readStringLine();

    std::cout << "Enter Age: ";
    int age = readInt(5, 100);

    std::cout << "Enter Gender (Male/Female/Other): ";
    std::string gender = readStringLine();

    std::cout << "Enter Email Address: ";
    std::string email = readStringLine();

    std::cout << "Enter Phone Number: ";
    std::string phone = readStringLine();

    std::cout << "Enter Residential Address: ";
    std::string address = readStringLine();

    std::cout << "Enter Department Name (e.g., Computer Science, Electrical): ";
    std::string department = readStringLine();

    std::cout << "Enter Current Semester (1-8): ";
    int semester = readInt(1, 8);

    std::cout << "\n--- Attendance Records ---\n";
    std::cout << "Enter Present Days: ";
    int present = readInt(0, 365);
    std::cout << "Enter Absent Days: ";
    int absent = readInt(0, 365);
    Attendance att(present, absent);

    std::cout << "\n--- Academic Marks Input (0-100 per subject) ---\n";
    std::cout << "Mathematics Marks: ";
    float math = readFloat(0.0f, 100.0f);
    std::cout << "Programming Marks: ";
    float prog = readFloat(0.0f, 100.0f);
    std::cout << "Data Structures Marks: ";
    float ds = readFloat(0.0f, 100.0f);
    std::cout << "Database Management Marks: ";
    float db = readFloat(0.0f, 100.0f);
    std::cout << "Operating Systems Marks: ";
    float os = readFloat(0.0f, 100.0f);
    Marks marks(math, prog, ds, db, os);

    std::cout << "\n--- Fee Structure ---\n";
    std::cout << "Enter Total Semester Fee: ";
    float totalFee = readFloat(0.0f, 1000000.0f);
    std::cout << "Enter Paid Fee: ";
    float paidFee = readFloat(0.0f, totalFee);
    std::cout << "Enter Last Payment Date (YYYY-MM-DD) or 'N/A': ";
    std::string payDate = readStringLine();
    FeeManager fees(totalFee, paidFee, payDate);

    Student student(id, name, age, gender, email, phone, address, department, semester, att, marks, fees);
    if (manager.addStudent(student)) {
        std::cout << "\nStudent record added and saved successfully!\n";
    } else {
        std::cout << "\nFailed to add student. A duplicate ID occurred.\n";
    }
}

void updateStudentUI(StudentManager& manager) {
    std::cout << "\n--- Update Student Record ---\n";
    std::cout << "Enter Student ID to update: ";
    int id = readInt();

    Student s;
    if (!manager.findStudentByID(id, s)) {
        std::cout << "Student with ID " << id << " not found!\n";
        return;
    }

    std::cout << "Current record for " << s.getName() << " found.\n";
    std::cout << "Choose section to update:\n";
    std::cout << "1. Personal Information (Name, Age, Address, Email, Phone, Gender)\n";
    std::cout << "2. Academic Info (Department, Semester)\n";
    std::cout << "3. Attendance Records (Present/Absent days)\n";
    std::cout << "4. Academic Marks\n";
    std::cout << "5. Fee Management Details\n";
    std::cout << "Enter Choice (1-5): ";
    
    int opt = readInt(1, 5);
    if (opt == 1) {
        std::cout << "New Name (Current: " << s.getName() << "): ";
        s.setName(readStringLine());
        std::cout << "New Age (Current: " << s.getAge() << "): ";
        s.setAge(readInt(5, 100));
        std::cout << "New Gender (Current: " << s.getGender() << "): ";
        s.setGender(readStringLine());
        std::cout << "New Email (Current: " << s.getEmail() << "): ";
        s.setEmail(readStringLine());
        std::cout << "New Phone (Current: " << s.getPhone() << "): ";
        s.setPhone(readStringLine());
        std::cout << "New Address (Current: " << s.getAddress() << "): ";
        s.setAddress(readStringLine());
    } else if (opt == 2) {
        std::cout << "New Department (Current: " << s.getDepartment() << "): ";
        s.setDepartment(readStringLine());
        std::cout << "New Semester (Current: " << s.getSemester() << "): ";
        s.setSemester(readInt(1, 8));
    } else if (opt == 3) {
        std::cout << "New Present Days (Current: " << s.getAttendance().getPresentDays() << "): ";
        int pres = readInt(0, 365);
        std::cout << "New Absent Days (Current: " << s.getAttendance().getAbsentDays() << "): ";
        int abs = readInt(0, 365);
        s.setAttendance(Attendance(pres, abs));
    } else if (opt == 4) {
        std::cout << "Math Marks (Current: " << s.getMarks().getMathematics() << "): ";
        float math = readFloat(0.0f, 100.0f);
        std::cout << "Prog Marks (Current: " << s.getMarks().getProgramming() << "): ";
        float prog = readFloat(0.0f, 100.0f);
        std::cout << "DS Marks (Current: " << s.getMarks().getDataStructures() << "): ";
        float ds = readFloat(0.0f, 100.0f);
        std::cout << "DBMS Marks (Current: " << s.getMarks().getDatabase() << "): ";
        float db = readFloat(0.0f, 100.0f);
        std::cout << "OS Marks (Current: " << s.getMarks().getOperatingSystems() << "): ";
        float os = readFloat(0.0f, 100.0f);
        s.setMarks(Marks(math, prog, ds, db, os));
    } else if (opt == 5) {
        std::cout << "Total Fee (Current: " << s.getFees().getTotalFee() << "): ";
        float tot = readFloat(0.0f, 1000000.0f);
        std::cout << "Record Additional Payment Amount (Remaining Balance: " << s.getFees().getRemainingFee() << "): ";
        float addPay = readFloat(0.0f, s.getFees().getRemainingFee());
        std::cout << "Payment Date (YYYY-MM-DD): ";
        std::string date = readStringLine();
        s.getFees().setTotalFee(tot);
        s.getFees().recordPayment(addPay, date);
    }

    s.updateScholarship();

    if (manager.updateStudent(id, s)) {
        std::cout << "\nStudent record updated successfully!\n";
    } else {
        std::cout << "\nFailed to update student records.\n";
    }
}

void deleteStudentUI(StudentManager& manager) {
    std::cout << "\n--- Delete Student Record ---\n";
    std::cout << "Enter Student ID to delete: ";
    int id = readInt();

    Student s;
    if (!manager.findStudentByID(id, s)) {
        std::cout << "Student with ID " << id << " not found!\n";
        return;
    }

    std::cout << "Are you sure you want to delete student: " << s.getName() << " (ID: " << id << ")? (y/n): ";
    std::string confirm = readStringLine();
    if (confirm == "y" || confirm == "Y") {
        if (manager.deleteStudent(id)) {
            std::cout << "Student record deleted successfully! (Use Undo in Admin Menu to restore if needed)\n";
        } else {
            std::cout << "Failed to delete student record.\n";
        }
    } else {
        std::cout << "Deletion cancelled.\n";
    }
}

void searchStudentUI(StudentManager& manager) {
    std::cout << "\n--- Search Student ---\n";
    std::cout << "1. O(1) Quick Search (using Hash Map Cache)\n";
    std::cout << "2. O(log n) Binary Search (requires sorting by Roll Number)\n";
    std::cout << "Enter search algorithm preference: ";
    int searchType = readInt(1, 2);

    std::cout << "Enter Student ID (Roll Number) to search: ";
    int id = readInt();

    Student result;
    bool found = false;

    if (searchType == 1) {
        found = manager.findStudentByID(id, result);
    } else {
        int idx = manager.binarySearchByID(id);
        if (idx != -1) {
            result = manager.getStudents()[idx];
            found = true;
        }
    }

    if (found) {
        std::cout << "\nStudent Record Found!\n";
        result.displayDetails();
    } else {
        std::cout << "\nStudent ID " << id << " was not found in the database.\n";
    }
}

void sortStudentsUI(StudentManager& manager) {
    std::cout << "\n--- Sort Students Record ---\n";
    std::cout << "1. Sort by Roll Number (ID) (STL sort)\n";
    std::cout << "2. Sort by Student Name (Custom Merge Sort)\n";
    std::cout << "3. Sort by CGPA (Custom Quick Sort Descending)\n";
    std::cout << "4. Sort by Attendance Rate (STL sort)\n";
    std::cout << "Enter choice (1-4): ";

    int choice = readInt(1, 4);
    switch (choice) {
        case 1:
            manager.sortByID();
            std::cout << "Students sorted by Roll Number.\n";
            break;
        case 2:
            manager.sortByNameCustom();
            std::cout << "Students sorted alphabetically by Name.\n";
            break;
        case 3:
            manager.sortByCGPACustom();
            std::cout << "Students sorted by CGPA (Highest to Lowest).\n";
            break;
        case 4:
            manager.sortByAttendance();
            std::cout << "Students sorted by Attendance percentage.\n";
            break;
        default:
            break;
    }
}

void generateReportsUI(StudentManager& manager) {
    std::cout << "\n--- Generate Reports ---\n";
    std::cout << "1. Department-wise Report\n";
    std::cout << "2. Semester-wise Report\n";
    std::cout << "3. Attendance Deficit Report (Below 75%)\n";
    std::cout << "4. Scholarship Eligibility Report\n";
    std::cout << "5. Pending Fee Invoice Report\n";
    std::cout << "6. Topper Report (Top 5 Overall)\n";
    std::cout << "Enter report type choice (1-6): ";

    int choice = readInt(1, 6);
    switch (choice) {
        case 1: {
            std::cout << "Enter Department Name: ";
            std::string dept = readStringLine();
            ReportGenerator::generateDepartmentReport(manager.getStudents(), dept);
            break;
        }
        case 2: {
            std::cout << "Enter Semester (1-8): ";
            int sem = readInt(1, 8);
            ReportGenerator::generateSemesterReport(manager.getStudents(), sem);
            break;
        }
        case 3:
            ReportGenerator::generateAttendanceReport(manager.getStudents(), 75.0f);
            break;
        case 4:
            ReportGenerator::generateScholarshipReport(manager.getStudents());
            break;
        case 5:
            ReportGenerator::generateFeePendingReport(manager.getStudents());
            break;
        case 6: {
            std::cout << "\nFinding top 5 students using STL Priority Queue heap implementation...\n";
            auto list = manager.getTop5StudentsByCGPA();
            std::cout << "\n=======================================================================\n";
            std::cout << "                   TOP 5 STUDENTS BY CGPA REPORT (HEAPS)               \n";
            std::cout << "=======================================================================\n";
            std::cout << std::left << std::setw(6) << "Rank"
                      << std::setw(10) << "ID" 
                      << std::setw(25) << "Name" 
                      << std::setw(20) << "Department" 
                      << std::setw(10) << "CGPA" << "\n";
            std::cout << "-----------------------------------------------------------------------\n";
            for (size_t i = 0; i < list.size(); ++i) {
                std::cout << std::left << std::setw(6) << (i + 1)
                          << std::setw(10) << list[i].getID()
                          << std::setw(25) << list[i].getName()
                          << std::setw(20) << list[i].getDepartment()
                          << std::fixed << std::setprecision(2) << std::setw(10) << list[i].getMarks().getCGPA() << "\n";
            }
            std::cout << "=======================================================================\n";
            break;
        }
        default:
            break;
    }
}
