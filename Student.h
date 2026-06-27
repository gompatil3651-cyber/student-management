#ifndef STUDENT_H
#define STUDENT_H

#include "Person.h"
#include "Attendance.h"
#include "Marks.h"
#include "FeeManager.h"
#include "Scholarship.h"
#include <string>
#include <iostream>

class Student : public Person {
private:
    int id; // Roll number/Student ID
    std::string department;
    int semester;

    // Composition of other domain modules
    Attendance attendance;
    Marks marks;
    FeeManager fees;
    Scholarship scholarship;

public:
    Student();
    Student(int id, const std::string& name, int age, const std::string& gender,
            const std::string& email, const std::string& phone, const std::string& address,
            const std::string& department, int semester,
            const Attendance& att, const Marks& m, const FeeManager& f);

    int getID() const;
    void setID(int id);

    std::string getDepartment() const;
    void setDepartment(const std::string& dept);

    int getSemester() const;
    void setSemester(int sem);

    // Sub-module references (for updating and displaying)
    Attendance& getAttendance();
    const Attendance& getAttendance() const;
    void setAttendance(const Attendance& att);

    Marks& getMarks();
    const Marks& getMarks() const;
    void setMarks(const Marks& m);

    FeeManager& getFees();
    const FeeManager& getFees() const;
    void setFees(const FeeManager& f);

    Scholarship& getScholarship();
    const Scholarship& getScholarship() const;
    void updateScholarship();

    // Overridden method from Person (Polymorphism)
    void displayDetails() const override;

    // Operator Overloading for comparing Student IDs
    bool operator==(const Student& other) const;
    bool operator<(const Student& other) const;

    // Serialization
    void serialize(std::ostream& os) const;
    void deserialize(std::istream& is);
};

#endif // STUDENT_H
