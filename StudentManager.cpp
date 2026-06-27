#include "StudentManager.h"
#include <algorithm>
#include <queue>
#include <iostream>
#include <iomanip>

StudentManager::StudentManager() {
    loadFromFile();
}

void StudentManager::syncMap() {
    studentMap.clear();
    for (const auto& s : students) {
        studentMap[s.getID()] = s;
    }
}

void StudentManager::addActivity(const std::string& activity) {
    activityQueue.push(activity);
    fileManager.logActivity(activity);
    if (activityQueue.size() > 10) {
        activityQueue.pop();
    }
}

std::vector<std::string> StudentManager::getRecentActivities() const {
    std::vector<std::string> list;
    std::queue<std::string> temp = activityQueue;
    while (!temp.empty()) {
        list.push_back(temp.front());
        temp.pop();
    }
    return list;
}

const std::vector<Student>& StudentManager::getStudents() const {
    return students;
}

// ==========================================
// CRUD Operations
// ==========================================

bool StudentManager::addStudent(const Student& student) {
    // Check for duplicate ID
    if (studentMap.find(student.getID()) != studentMap.end()) {
        addActivity("WARNING: Add Student failed. Duplicate ID " + std::to_string(student.getID()));
        return false;
    }
    
    students.push_back(student);
    studentMap[student.getID()] = student;
    addActivity("SUCCESS: Added student " + student.getName() + " (ID: " + std::to_string(student.getID()) + ")");
    saveToFile();
    return true;
}

bool StudentManager::updateStudent(int id, const Student& updatedStudent) {
    auto it = std::find_if(students.begin(), students.end(), [id](const Student& s) {
        return s.getID() == id;
    });

    if (it != students.end()) {
        *it = updatedStudent;
        studentMap[id] = updatedStudent;
        addActivity("SUCCESS: Updated student " + updatedStudent.getName() + " (ID: " + std::to_string(id) + ")");
        saveToFile();
        return true;
    }
    
    addActivity("WARNING: Update failed. Student ID " + std::to_string(id) + " not found.");
    return false;
}

bool StudentManager::deleteStudent(int id) {
    auto it = std::find_if(students.begin(), students.end(), [id](const Student& s) {
        return s.getID() == id;
    });

    if (it != students.end()) {
        undoStack.push(*it); // Store for undo delete operation
        addActivity("SUCCESS: Deleted student " + it->getName() + " (ID: " + std::to_string(id) + ")");
        students.erase(it);
        studentMap.erase(id);
        saveToFile();
        return true;
    }

    addActivity("WARNING: Delete failed. Student ID " + std::to_string(id) + " not found.");
    return false;
}

bool StudentManager::undoDelete() {
    if (undoStack.empty()) {
        addActivity("WARNING: Undo failed. No deleted students to restore.");
        return false;
    }

    Student restored = undoStack.top();
    undoStack.pop();

    students.push_back(restored);
    studentMap[restored.getID()] = restored;
    addActivity("SUCCESS: Undid delete. Restored student " + restored.getName() + " (ID: " + std::to_string(restored.getID()) + ")");
    saveToFile();
    return true;
}

// ==========================================
// Search Operations
// ==========================================

bool StudentManager::findStudentByID(int id, Student& result) {
    auto it = studentMap.find(id);
    if (it != studentMap.end()) {
        result = it->second;
        addActivity("SUCCESS: Looked up Student ID " + std::to_string(id) + " (O(1) Map)");
        return true;
    }
    return false;
}

int StudentManager::binarySearchByID(int id) {
    sortByID();

    int low = 0;
    int high = static_cast<int>(students.size()) - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (students[mid].getID() == id) {
            addActivity("SUCCESS: Searched Student ID " + std::to_string(id) + " (O(log n) Binary Search)");
            return mid;
        }
        if (students[mid].getID() < id) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    
    addActivity("WARNING: Binary Search failed to find ID " + std::to_string(id));
    return -1;
}

// ==========================================
// Sorting Operations
// ==========================================

void StudentManager::sortByID() {
    std::sort(students.begin(), students.end());
    addActivity("SUCCESS: Sorted students by ID (Roll Number)");
}

void StudentManager::sortByAttendance() {
    std::sort(students.begin(), students.end(), [](const Student& a, const Student& b) {
        return a.getAttendance().getAttendancePercentage() > b.getAttendance().getAttendancePercentage();
    });
    addActivity("SUCCESS: Sorted students by Attendance Rate (Descending)");
}

// Custom Merge Sort by Name
void StudentManager::sortByNameCustom() {
    if (students.size() <= 1) return;
    mergeSort(students, 0, static_cast<int>(students.size()) - 1);
    addActivity("SUCCESS: Sorted students by Name (Custom Merge Sort)");
}

void StudentManager::mergeSort(std::vector<Student>& vec, int left, int right) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    mergeSort(vec, left, mid);
    mergeSort(vec, mid + 1, right);
    merge(vec, left, mid, right);
}

void StudentManager::merge(std::vector<Student>& vec, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    std::vector<Student> L(n1);
    std::vector<Student> R(n2);

    for (int i = 0; i < n1; ++i) L[i] = vec[left + i];
    for (int j = 0; j < n2; ++j) R[j] = vec[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i].getName() <= R[j].getName()) {
            vec[k] = L[i];
            i++;
        } else {
            vec[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1) {
        vec[k] = L[i];
        i++;
        k++;
    }
    while (j < n2) {
        vec[k] = R[j];
        j++;
        k++;
    }
}

// Custom Quick Sort by CGPA (Descending)
void StudentManager::sortByCGPACustom() {
    if (students.size() <= 1) return;
    quickSort(students, 0, static_cast<int>(students.size()) - 1);
    addActivity("SUCCESS: Sorted students by CGPA (Custom Quick Sort Descending)");
}

void StudentManager::quickSort(std::vector<Student>& vec, int low, int high) {
    if (low >= high) return;
    int pi = partition(vec, low, high);
    quickSort(vec, low, pi - 1);
    quickSort(vec, pi + 1, high);
}

int StudentManager::partition(std::vector<Student>& vec, int low, int high) {
    float pivot = vec[high].getMarks().getCGPA();
    int i = low - 1;

    for (int j = low; j < high; ++j) {
        if (vec[j].getMarks().getCGPA() >= pivot) {
            i++;
            std::swap(vec[i], vec[j]);
        }
    }
    std::swap(vec[i + 1], vec[high]);
    return i + 1;
}

// ==========================================
// Priority Queue Operations (Top 5)
// ==========================================

struct CompareCGPAHeap {
    bool operator()(const Student& a, const Student& b) {
        return a.getMarks().getCGPA() > b.getMarks().getCGPA();
    }
};

std::vector<Student> StudentManager::getTop5StudentsByCGPA() const {
    std::priority_queue<Student, std::vector<Student>, CompareCGPAHeap> minHeap;
    for (const auto& s : students) {
        minHeap.push(s);
        if (minHeap.size() > 5) {
            minHeap.pop();
        }
    }

    std::vector<Student> top5;
    while (!minHeap.empty()) {
        top5.push_back(minHeap.top());
        minHeap.pop();
    }
    std::reverse(top5.begin(), top5.end());
    return top5;
}

struct CompareAttendanceHeap {
    bool operator()(const Student& a, const Student& b) {
        return a.getAttendance().getAttendancePercentage() > b.getAttendance().getAttendancePercentage();
    }
};

std::vector<Student> StudentManager::getTop5StudentsByAttendance() const {
    std::priority_queue<Student, std::vector<Student>, CompareAttendanceHeap> minHeap;
    for (const auto& s : students) {
        minHeap.push(s);
        if (minHeap.size() > 5) {
            minHeap.pop();
        }
    }

    std::vector<Student> top5;
    while (!minHeap.empty()) {
        top5.push_back(minHeap.top());
        minHeap.pop();
    }
    std::reverse(top5.begin(), top5.end());
    return top5;
}

// ==========================================
// File Sync & Backup
// ==========================================

bool StudentManager::loadFromFile() {
    bool success = fileManager.readRecords(students);
    syncMap();
    return success;
}

bool StudentManager::saveToFile() {
    return fileManager.saveRecords(students);
}

bool StudentManager::backupData() {
    bool success = fileManager.backupRecords(students);
    if (success) addActivity("SUCCESS: Backed up database to backup.dat");
    return success;
}

bool StudentManager::restoreData() {
    bool success = fileManager.restoreRecords(students);
    if (success) {
        syncMap();
        addActivity("SUCCESS: Restored database from backup.dat");
        saveToFile();
    }
    return success;
}

bool StudentManager::exportToCSV(const std::string& filePath) {
    bool success = fileManager.exportToCSV(filePath, students);
    if (success) addActivity("SUCCESS: Exported data to CSV: " + filePath);
    return success;
}

// ==========================================
// Dashboard Statistics Display
// ==========================================

void StudentManager::displayDashboard() const {
    int total = static_cast<int>(students.size());
    int maleCount = 0;
    int femaleCount = 0;
    float sumCGPA = 0.0f;
    float highestCGPA = 0.0f;
    float lowestCGPA = total > 0 ? 10.0f : 0.0f;
    float sumAttendance = 0.0f;
    float totalFeesCollected = 0.0f;
    float totalFeesPending = 0.0f;

    for (const auto& s : students) {
        if (s.getGender() == "Male" || s.getGender() == "M" || s.getGender() == "male") maleCount++;
        else if (s.getGender() == "Female" || s.getGender() == "F" || s.getGender() == "female") femaleCount++;

        float cgpa = s.getMarks().getCGPA();
        sumCGPA += cgpa;
        if (cgpa > highestCGPA) highestCGPA = cgpa;
        if (cgpa < lowestCGPA) lowestCGPA = cgpa;

        sumAttendance += s.getAttendance().getAttendancePercentage();
        totalFeesCollected += s.getFees().getPaidFee();
        totalFeesPending += s.getFees().getRemainingFee();
    }

    float avgCGPA = total > 0 ? sumCGPA / total : 0.0f;
    float avgAttendance = total > 0 ? sumAttendance / total : 0.0f;

    std::cout << "\n==================================================\n";
    std::cout << "               UNIVERSITY DASHBOARD               \n";
    std::cout << "==================================================\n";
    std::cout << std::left << std::setw(25) << "Total Enrolled Students:" << total << "\n";
    std::cout << std::left << std::setw(25) << "Male Students:" << maleCount << "\n";
    std::cout << std::left << std::setw(25) << "Female Students:" << femaleCount << "\n";
    std::cout << "---------------- Academic stats ------------------\n";
    std::cout << std::left << std::setw(25) << "Average CGPA:" << std::fixed << std::setprecision(2) << avgCGPA << " / 10.00\n";
    std::cout << std::left << std::setw(25) << "Highest CGPA:" << highestCGPA << "\n";
    std::cout << std::left << std::setw(25) << "Lowest CGPA:" << lowestCGPA << "\n";
    std::cout << "---------------- Attendance stats ----------------\n";
    std::cout << std::left << std::setw(25) << "Average Attendance Rate:" << avgAttendance << "%\n";
    std::cout << "---------------- Financial stats -----------------\n";
    std::cout << std::left << std::setw(25) << "Total Fees Collected:" << totalFeesCollected << "\n";
    std::cout << std::left << std::setw(25) << "Total Fees Pending:" << totalFeesPending << "\n";
    std::cout << "==================================================\n";
}
