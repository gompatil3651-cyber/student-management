#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <vector>
#include <string>
#include "Student.h"

class FileManager {
private:
    std::string dataFilePath;
    std::string backupFilePath;
    std::string logFilePath;

    std::string getCurrentTimestamp() const;

public:
    FileManager();
    FileManager(const std::string& dataPath, const std::string& backupPath, const std::string& logPath);

    // Save and Read Student records in binary format
    bool saveRecords(const std::vector<Student>& students);
    bool readRecords(std::vector<Student>& students);

    // Backup and Restore
    bool backupRecords(const std::vector<Student>& students);
    bool restoreRecords(std::vector<Student>& students);

    // Activity Logging
    void logActivity(const std::string& activity);
    std::vector<std::string> getLogs() const;

    // Export to CSV
    bool exportToCSV(const std::string& csvPath, const std::vector<Student>& students);
};

#endif // FILEMANAGER_H
