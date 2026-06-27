#include "FileManager.h"
#include <fstream>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <iostream>

FileManager::FileManager() 
    : dataFilePath("students.dat"), backupFilePath("backup.dat"), logFilePath("logs.txt") {}

FileManager::FileManager(const std::string& dataPath, const std::string& backupPath, const std::string& logPath)
    : dataFilePath(dataPath), backupFilePath(backupPath), logFilePath(logPath) {}

std::string FileManager::getCurrentTimestamp() const {
    std::time_t now = std::time(nullptr);
    std::tm* ltm = std::localtime(&now);
    char buffer[25];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", ltm);
    return std::string(buffer);
}

bool FileManager::saveRecords(const std::vector<Student>& students) {
    std::ofstream os(dataFilePath, std::ios::binary);
    if (!os) {
        logActivity("ERROR: Failed to open " + dataFilePath + " for writing.");
        return false;
    }
    
    size_t count = students.size();
    os.write(reinterpret_cast<const char*>(&count), sizeof(count));
    
    for (const auto& student : students) {
        student.serialize(os);
    }
    
    logActivity("SUCCESS: Saved " + std::to_string(count) + " student records.");
    return true;
}

bool FileManager::readRecords(std::vector<Student>& students) {
    std::ifstream is(dataFilePath, std::ios::binary);
    if (!is) {
        logActivity("INFO: No student database file found. Starting with empty database.");
        return false;
    }
    
    size_t count = 0;
    is.read(reinterpret_cast<char*>(&count), sizeof(count));
    if (!is) {
        return false;
    }
    
    students.clear();
    students.reserve(count);
    
    for (size_t i = 0; i < count; ++i) {
        Student student;
        student.deserialize(is);
        if (!is) {
            logActivity("ERROR: Corrupt data file reading student " + std::to_string(i+1));
            return false;
        }
        students.push_back(student);
    }
    
    logActivity("SUCCESS: Loaded " + std::to_string(count) + " student records from " + dataFilePath);
    return true;
}

bool FileManager::backupRecords(const std::vector<Student>& students) {
    std::ofstream os(backupFilePath, std::ios::binary);
    if (!os) {
        logActivity("ERROR: Failed to open backup file " + backupFilePath + " for writing.");
        return false;
    }
    
    size_t count = students.size();
    os.write(reinterpret_cast<const char*>(&count), sizeof(count));
    
    for (const auto& student : students) {
        student.serialize(os);
    }
    
    logActivity("SUCCESS: Created backup with " + std::to_string(count) + " student records.");
    return true;
}

bool FileManager::restoreRecords(std::vector<Student>& students) {
    std::ifstream is(backupFilePath, std::ios::binary);
    if (!is) {
        logActivity("ERROR: No backup file found at " + backupFilePath);
        return false;
    }
    
    size_t count = 0;
    is.read(reinterpret_cast<char*>(&count), sizeof(count));
    if (!is) {
        return false;
    }
    
    students.clear();
    students.reserve(count);
    
    for (size_t i = 0; i < count; ++i) {
        Student student;
        student.deserialize(is);
        if (!is) {
            logActivity("ERROR: Corrupt backup file reading student " + std::to_string(i+1));
            return false;
        }
        students.push_back(student);
    }
    
    logActivity("SUCCESS: Restored " + std::to_string(count) + " student records from backup.");
    return true;
}

void FileManager::logActivity(const std::string& activity) {
    std::ofstream logFile(logFilePath, std::ios::app);
    if (logFile) {
        logFile << "[" << getCurrentTimestamp() << "] " << activity << "\n";
    }
}

std::vector<std::string> FileManager::getLogs() const {
    std::vector<std::string> logs;
    std::ifstream logFile(logFilePath);
    if (logFile) {
        std::string line;
        while (std::getline(logFile, line)) {
            logs.push_back(line);
        }
    }
    return logs;
}

bool FileManager::exportToCSV(const std::string& csvPath, const std::vector<Student>& students) {
    std::ofstream csv(csvPath);
    if (!csv) {
        logActivity("ERROR: Failed to open CSV file " + csvPath + " for writing.");
        return false;
    }
    
    // Header row
    csv << "ID,Name,Age,Gender,Email,Phone,Address,Department,Semester,"
        << "Present Days,Absent Days,Attendance Percentage,"
        << "Math,Programming,Data Structures,Database,Operating Systems,"
        << "Total Marks,Average Marks,Percentage,Grade,CGPA,"
        << "Total Fee,Paid Fee,Remaining Fee,Payment Date,Payment Status,"
        << "Scholarship Eligible,Scholarship Details\n";
        
    for (const auto& s : students) {
        csv << s.getID() << ","
            << "\"" << s.getName() << "\","
            << s.getAge() << ","
            << s.getGender() << ","
            << s.getEmail() << ","
            << s.getPhone() << ","
            << "\"" << s.getAddress() << "\","
            << "\"" << s.getDepartment() << "\","
            << s.getSemester() << ","
            << s.getAttendance().getPresentDays() << ","
            << s.getAttendance().getAbsentDays() << ","
            << std::fixed << std::setprecision(2) << s.getAttendance().getAttendancePercentage() << ","
            << s.getMarks().getMathematics() << ","
            << s.getMarks().getProgramming() << ","
            << s.getMarks().getDataStructures() << ","
            << s.getMarks().getDatabase() << ","
            << s.getMarks().getOperatingSystems() << ","
            << s.getMarks().getTotalMarks() << ","
            << s.getMarks().getAverage() << ","
            << s.getMarks().getPercentage() << ","
            << s.getMarks().getGrade() << ","
            << s.getMarks().getCGPA() << ","
            << s.getFees().getTotalFee() << ","
            << s.getFees().getPaidFee() << ","
            << s.getFees().getRemainingFee() << ","
            << s.getFees().getPaymentDate() << ","
            << s.getFees().getPaymentStatus() << ","
            << (s.getScholarship().getIsEligible() ? "Eligible" : "Not Eligible") << ","
            << "\"" << s.getScholarship().getDetails() << "\"\n";
    }
    
    logActivity("SUCCESS: Exported " + std::to_string(students.size()) + " records to CSV: " + csvPath);
    return true;
}
