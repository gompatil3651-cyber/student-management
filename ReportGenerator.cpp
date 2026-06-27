#include "ReportGenerator.h"
#include <iostream>
#include <iomanip>
#include <algorithm>

void ReportGenerator::generateDepartmentReport(const std::vector<Student>& students, const std::string& dept) {
    std::cout << "\n=======================================================================\n";
    std::cout << "                   DEPARTMENT REPORT: " << dept << "\n";
    std::cout << "=======================================================================\n";
    std::cout << std::left << std::setw(10) << "ID" 
              << std::setw(25) << "Name" 
              << std::setw(10) << "Semester" 
              << std::setw(10) << "CGPA" 
              << std::setw(15) << "Attendance" << "\n";
    std::cout << "-----------------------------------------------------------------------\n";

    int count = 0;
    for (const auto& s : students) {
        if (s.getDepartment() == dept) {
            std::cout << std::left << std::setw(10) << s.getID()
                      << std::setw(25) << s.getName()
                      << std::setw(10) << s.getSemester()
                      << std::fixed << std::setprecision(2) << std::setw(10) << s.getMarks().getCGPA()
                      << std::setw(15) << (std::to_string(s.getAttendance().getAttendancePercentage()).substr(0, 5) + "%") << "\n";
            count++;
        }
    }

    if (count == 0) {
        std::cout << "No students found in department: " << dept << "\n";
    } else {
        std::cout << "-----------------------------------------------------------------------\n";
        std::cout << "Total Students: " << count << "\n";
    }
    std::cout << "=======================================================================\n";
}

void ReportGenerator::generateSemesterReport(const std::vector<Student>& students, int semester) {
    std::cout << "\n=======================================================================\n";
    std::cout << "                     SEMESTER REPORT: Semester " << semester << "\n";
    std::cout << "=======================================================================\n";
    std::cout << std::left << std::setw(10) << "ID" 
              << std::setw(25) << "Name" 
              << std::setw(20) << "Department" 
              << std::setw(10) << "CGPA" << "\n";
    std::cout << "-----------------------------------------------------------------------\n";

    int count = 0;
    for (const auto& s : students) {
        if (s.getSemester() == semester) {
            std::cout << std::left << std::setw(10) << s.getID()
                      << std::setw(25) << s.getName()
                      << std::setw(20) << s.getDepartment()
                      << std::fixed << std::setprecision(2) << s.getMarks().getCGPA() << "\n";
            count++;
        }
    }

    if (count == 0) {
        std::cout << "No students found in Semester " << semester << "\n";
    } else {
        std::cout << "-----------------------------------------------------------------------\n";
        std::cout << "Total Students: " << count << "\n";
    }
    std::cout << "=======================================================================\n";
}

void ReportGenerator::generateAttendanceReport(const std::vector<Student>& students, float thresholdPercentage) {
    std::cout << "\n=======================================================================\n";
    std::cout << "             ATTENDANCE DEFICIT REPORT (Below " << thresholdPercentage << "%)\n";
    std::cout << "=======================================================================\n";
    std::cout << std::left << std::setw(10) << "ID" 
              << std::setw(25) << "Name" 
              << std::setw(20) << "Department" 
              << std::setw(15) << "Attendance %" << "\n";
    std::cout << "-----------------------------------------------------------------------\n";

    int count = 0;
    for (const auto& s : students) {
        float rate = s.getAttendance().getAttendancePercentage();
        if (rate < thresholdPercentage) {
            std::cout << std::left << std::setw(10) << s.getID()
                      << std::setw(25) << s.getName()
                      << std::setw(20) << s.getDepartment()
                      << std::fixed << std::setprecision(2) << rate << "%\n";
            count++;
        }
    }

    if (count == 0) {
        std::cout << "Great job! All students have attendance >= " << thresholdPercentage << "%\n";
    } else {
        std::cout << "-----------------------------------------------------------------------\n";
        std::cout << "Total Students with Deficit: " << count << "\n";
    }
    std::cout << "=======================================================================\n";
}

void ReportGenerator::generateScholarshipReport(const std::vector<Student>& students) {
    std::cout << "\n=======================================================================\n";
    std::cout << "                   SCHOLARSHIP ELIGIBILITY REPORT                      \n";
    std::cout << "=======================================================================\n";
    std::cout << std::left << std::setw(10) << "ID" 
              << std::setw(25) << "Name" 
              << std::setw(10) << "CGPA" 
              << std::setw(15) << "Attendance" 
              << std::setw(10) << "Fees Status" << "\n";
    std::cout << "-----------------------------------------------------------------------\n";

    int count = 0;
    for (const auto& s : students) {
        if (s.getScholarship().getIsEligible()) {
            std::cout << std::left << std::setw(10) << s.getID()
                      << std::setw(25) << s.getName()
                      << std::setw(10) << std::fixed << std::setprecision(2) << s.getMarks().getCGPA()
                      << std::setw(15) << (std::to_string(s.getAttendance().getAttendancePercentage()).substr(0, 5) + "%")
                      << std::setw(10) << s.getFees().getPaymentStatus() << "\n";
            count++;
        }
    }

    if (count == 0) {
        std::cout << "No scholarship eligible students found.\n";
    } else {
        std::cout << "-----------------------------------------------------------------------\n";
        std::cout << "Total Eligible Students: " << count << "\n";
    }
    std::cout << "=======================================================================\n";
}

void ReportGenerator::generateFeePendingReport(const std::vector<Student>& students) {
    std::cout << "\n=======================================================================\n";
    std::cout << "                     PENDING FEES REPORT                               \n";
    std::cout << "=======================================================================\n";
    std::cout << std::left << std::setw(10) << "ID" 
              << std::setw(25) << "Name" 
              << std::setw(15) << "Total Fee" 
              << std::setw(15) << "Paid Fee" 
              << std::setw(15) << "Remaining Fee" << "\n";
    std::cout << "-----------------------------------------------------------------------\n";

    int count = 0;
    float grandTotalRemaining = 0.0f;
    for (const auto& s : students) {
        float remaining = s.getFees().getRemainingFee();
        if (remaining > 0.0f) {
            std::cout << std::left << std::setw(10) << s.getID()
                      << std::setw(25) << s.getName()
                      << std::fixed << std::setprecision(2) 
                      << std::setw(15) << s.getFees().getTotalFee()
                      << std::setw(15) << s.getFees().getPaidFee()
                      << std::setw(15) << remaining << "\n";
            count++;
            grandTotalRemaining += remaining;
        }
    }

    if (count == 0) {
        std::cout << "All clear! No students have pending fees.\n";
    } else {
        std::cout << "-----------------------------------------------------------------------\n";
        std::cout << "Total Students Pending: " << count << "\n";
        std::cout << "Grand Total Remaining:  " << std::fixed << std::setprecision(2) << grandTotalRemaining << "\n";
    }
    std::cout << "=======================================================================\n";
}

void ReportGenerator::generateTopperReport(const std::vector<Student>& students) {
    std::cout << "\n=======================================================================\n";
    std::cout << "                         TOP PERFORMERS REPORT                         \n";
    std::cout << "=======================================================================\n";
    
    if (students.empty()) {
        std::cout << "No student records available.\n";
        std::cout << "=======================================================================\n";
        return;
    }

    // Copy to sort
    std::vector<Student> sortedStudents = students;
    
    // Sort descending by CGPA using standard sort
    std::sort(sortedStudents.begin(), sortedStudents.end(), [](const Student& a, const Student& b) {
        return a.getMarks().getCGPA() > b.getMarks().getCGPA();
    });

    std::cout << std::left << std::setw(6) << "Rank"
              << std::setw(10) << "ID" 
              << std::setw(25) << "Name" 
              << std::setw(20) << "Department" 
              << std::setw(10) << "CGPA" << "\n";
    std::cout << "-----------------------------------------------------------------------\n";

    size_t limit = std::min(sortedStudents.size(), size_t(5)); // Top 5
    for (size_t i = 0; i < limit; ++i) {
        const auto& s = sortedStudents[i];
        std::cout << std::left << std::setw(6) << (i + 1)
                  << std::setw(10) << s.getID()
                  << std::setw(25) << s.getName()
                  << std::setw(20) << s.getDepartment()
                  << std::fixed << std::setprecision(2) << std::setw(10) << s.getMarks().getCGPA() << "\n";
    }
    std::cout << "=======================================================================\n";
}
