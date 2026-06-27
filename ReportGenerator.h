#ifndef REPORTGENERATOR_H
#define REPORTGENERATOR_H

#include <vector>
#include <string>
#include "Student.h"

class ReportGenerator {
public:
    static void generateDepartmentReport(const std::vector<Student>& students, const std::string& dept);
    static void generateSemesterReport(const std::vector<Student>& students, int semester);
    static void generateAttendanceReport(const std::vector<Student>& students, float thresholdPercentage = 75.0f);
    static void generateScholarshipReport(const std::vector<Student>& students);
    static void generateFeePendingReport(const std::vector<Student>& students);
    static void generateTopperReport(const std::vector<Student>& students);
};

#endif // REPORTGENERATOR_H
