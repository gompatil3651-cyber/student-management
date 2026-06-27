#ifndef STUDENTMANAGER_H
#define STUDENTMANAGER_H

#include <vector>
#include <unordered_map>
#include <stack>
#include <queue>
#include <string>
#include "Student.h"
#include "FileManager.h"

class StudentManager {
private:
    std::vector<Student> students;
    std::unordered_map<int, Student> studentMap; // O(1) lookup map cache
    std::stack<Student> undoStack;              // Stack for undo delete
    std::queue<std::string> activityQueue;      // Queue for last 10 activities

    FileManager fileManager;

    void syncMap();
    void addActivity(const std::string& activity);

    // Custom Sorting Algorithms (Merge Sort by Name)
    void mergeSort(std::vector<Student>& vec, int left, int right);
    void merge(std::vector<Student>& vec, int left, int mid, int right);

    // Custom Sorting Algorithms (Quick Sort by CGPA)
    void quickSort(std::vector<Student>& vec, int low, int high);
    int partition(std::vector<Student>& vec, int low, int high);

public:
    StudentManager();

    // CRUD Operations
    bool addStudent(const Student& student);
    bool updateStudent(int id, const Student& updatedStudent);
    bool deleteStudent(int id);
    bool undoDelete(); // Restores last deleted student

    // Search operations
    int binarySearchByID(int id); // O(log n) Search on sorted vector
    bool findStudentByID(int id, Student& result); // O(1) Map Lookup

    // Sorting Operations
    void sortByID();          // Sorts using STL sort
    void sortByNameCustom();  // Sorts using custom Merge Sort
    void sortByCGPACustom();  // Sorts using custom Quick Sort
    void sortByAttendance();  // Sorts using STL sort

    // Priority Queue operations for quick reports
    std::vector<Student> getTop5StudentsByCGPA() const;
    std::vector<Student> getTop5StudentsByAttendance() const;

    // Getters
    const std::vector<Student>& getStudents() const;
    std::vector<std::string> getRecentActivities() const;

    // File synchronization
    bool loadFromFile();
    bool saveToFile();
    bool backupData();
    bool restoreData();
    bool exportToCSV(const std::string& filePath);

    // Dashboard Statistics
    void displayDashboard() const;
};

#endif // STUDENTMANAGER_H
