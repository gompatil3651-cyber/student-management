#include "Student.h"
#include <iomanip>

Student::Student() : Person(), id(0), semester(1) {
    updateScholarship();
}

Student::Student(int id, const std::string& name, int age, const std::string& gender,
                 const std::string& email, const std::string& phone, const std::string& address,
                 const std::string& dept, int sem,
                 const Attendance& att, const Marks& m, const FeeManager& f)
    : Person(name, age, gender, email, phone, address), id(id), department(dept), semester(sem),
      attendance(att), marks(m), fees(f) {
    updateScholarship();
}

int Student::getID() const { return id; }
void Student::setID(int i) { id = i; }

std::string Student::getDepartment() const { return department; }
void Student::setDepartment(const std::string& dept) { department = dept; }

int Student::getSemester() const { return semester; }
void Student::setSemester(int sem) { semester = sem; }

Attendance& Student::getAttendance() { return attendance; }
const Attendance& Student::getAttendance() const { return attendance; }
void Student::setAttendance(const Attendance& att) {
    attendance = att;
    updateScholarship();
}

Marks& Student::getMarks() { return marks; }
const Marks& Student::getMarks() const { return marks; }
void Student::setMarks(const Marks& m) {
    marks = m;
    updateScholarship();
}

FeeManager& Student::getFees() { return fees; }
const FeeManager& Student::getFees() const { return fees; }
void Student::setFees(const FeeManager& f) {
    fees = f;
    updateScholarship();
}

Scholarship& Student::getScholarship() { return scholarship; }
const Scholarship& Student::getScholarship() const { return scholarship; }

void Student::updateScholarship() {
    scholarship.checkEligibility(marks, attendance, fees);
}

void Student::displayDetails() const {
    std::cout << "==================================================\n";
    std::cout << "          STUDENT PROFILE: " << name << " (ID: " << id << ")\n";
    std::cout << "==================================================\n";
    std::cout << std::left << std::setw(20) << "Name:" << name << "\n";
    std::cout << std::left << std::setw(20) << "Age:" << age << "\n";
    std::cout << std::left << std::setw(20) << "Gender:" << gender << "\n";
    std::cout << std::left << std::setw(20) << "Email:" << email << "\n";
    std::cout << std::left << std::setw(20) << "Phone:" << phone << "\n";
    std::cout << std::left << std::setw(20) << "Address:" << address << "\n";
    std::cout << std::left << std::setw(20) << "Department:" << department << "\n";
    std::cout << std::left << std::setw(20) << "Semester:" << semester << "\n";
    std::cout << "----------------- Attendance ---------------------\n";
    attendance.display();
    std::cout << "-------------------- Marks -----------------------\n";
    marks.display();
    std::cout << "-------------------- Fees ------------------------\n";
    fees.display();
    std::cout << "----------------- Scholarship --------------------\n";
    scholarship.display();
    std::cout << "==================================================\n";
}

bool Student::operator==(const Student& other) const {
    return this->id == other.id;
}

bool Student::operator<(const Student& other) const {
    return this->id < other.id;
}

void Student::serialize(std::ostream& os) const {
    // Write ID
    os.write(reinterpret_cast<const char*>(&id), sizeof(id));
    
    // Write Person Fields
    auto writeStr = [&](const std::string& str) {
        size_t len = str.size();
        os.write(reinterpret_cast<const char*>(&len), sizeof(len));
        os.write(str.data(), len);
    };

    writeStr(name);
    os.write(reinterpret_cast<const char*>(&age), sizeof(age));
    writeStr(gender);
    writeStr(email);
    writeStr(phone);
    writeStr(address);

    // Write Student Fields
    writeStr(department);
    os.write(reinterpret_cast<const char*>(&semester), sizeof(semester));

    // Delegate serialization to components
    attendance.serialize(os);
    marks.serialize(os);
    fees.serialize(os);
    scholarship.serialize(os);
}

void Student::deserialize(std::istream& is) {
    // Read ID
    is.read(reinterpret_cast<char*>(&id), sizeof(id));

    // Read Person Fields
    auto readStr = [&](std::string& str) {
        size_t len = 0;
        is.read(reinterpret_cast<char*>(&len), sizeof(len));
        str.resize(len);
        is.read(&str[0], len);
    };

    readStr(name);
    is.read(reinterpret_cast<char*>(&age), sizeof(age));
    readStr(gender);
    readStr(email);
    readStr(phone);
    readStr(address);

    // Read Student Fields
    readStr(department);
    is.read(reinterpret_cast<char*>(&semester), sizeof(semester));

    // Delegate deserialization to components
    attendance.deserialize(is);
    marks.deserialize(is);
    fees.deserialize(is);
    scholarship.deserialize(is);
}
