#include "Attendance.h"
#include <iomanip>

Attendance::Attendance() : presentDays(0), absentDays(0), attendancePercentage(0.0f) {}

Attendance::Attendance(int present, int absent) : presentDays(present), absentDays(absent), attendancePercentage(0.0f) {
    calculatePercentage();
}

int Attendance::getPresentDays() const { return presentDays; }
void Attendance::setPresentDays(int present) {
    presentDays = present;
    calculatePercentage();
}

int Attendance::getAbsentDays() const { return absentDays; }
void Attendance::setAbsentDays(int absent) {
    absentDays = absent;
    calculatePercentage();
}

float Attendance::getAttendancePercentage() const { return attendancePercentage; }

void Attendance::calculatePercentage() {
    int total = presentDays + absentDays;
    if (total == 0) {
        attendancePercentage = 0.0f;
    } else {
        attendancePercentage = (static_cast<float>(presentDays) / total) * 100.0f;
    }
}

void Attendance::display() const {
    std::cout << std::left << std::setw(25) << "Present Days:" << presentDays << "\n";
    std::cout << std::left << std::setw(25) << "Absent Days:" << absentDays << "\n";
    std::cout << std::left << std::setw(25) << "Total Days:" << (presentDays + absentDays) << "\n";
    std::cout << std::left << std::setw(25) << "Attendance Rate:" << std::fixed << std::setprecision(2) << attendancePercentage << "%\n";
}

void Attendance::serialize(std::ostream& os) const {
    os.write(reinterpret_cast<const char*>(&presentDays), sizeof(presentDays));
    os.write(reinterpret_cast<const char*>(&absentDays), sizeof(absentDays));
    os.write(reinterpret_cast<const char*>(&attendancePercentage), sizeof(attendancePercentage));
}

void Attendance::deserialize(std::istream& is) {
    is.read(reinterpret_cast<char*>(&presentDays), sizeof(presentDays));
    is.read(reinterpret_cast<char*>(&absentDays), sizeof(absentDays));
    is.read(reinterpret_cast<char*>(&attendancePercentage), sizeof(attendancePercentage));
}
