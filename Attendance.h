#ifndef ATTENDANCE_H
#define ATTENDANCE_H

#include <iostream>

class Attendance {
private:
    int presentDays;
    int absentDays;
    float attendancePercentage;

public:
    Attendance();
    Attendance(int present, int absent);

    int getPresentDays() const;
    void setPresentDays(int present);

    int getAbsentDays() const;
    void setAbsentDays(int absent);

    float getAttendancePercentage() const;
    void calculatePercentage();
    
    void display() const;

    // Binary Serialization helpers
    void serialize(std::ostream& os) const;
    void deserialize(std::istream& is);
};

#endif // ATTENDANCE_H
