#include "Marks.h"
#include <iomanip>

Marks::Marks() 
    : mathematics(0.0f), programming(0.0f), dataStructures(0.0f), database(0.0f), operatingSystems(0.0f),
      totalMarks(0.0f), average(0.0f), percentage(0.0f), grade("F"), cgpa(0.0f) {}

Marks::Marks(float math, float prog, float ds, float db, float os)
    : mathematics(math), programming(prog), dataStructures(ds), database(db), operatingSystems(os) {
    calculateStats();
}

float Marks::getMathematics() const { return mathematics; }
void Marks::setMathematics(float math) { mathematics = math; calculateStats(); }

float Marks::getProgramming() const { return programming; }
void Marks::setProgramming(float prog) { programming = prog; calculateStats(); }

float Marks::getDataStructures() const { return dataStructures; }
void Marks::setDataStructures(float ds) { dataStructures = ds; calculateStats(); }

float Marks::getDatabase() const { return database; }
void Marks::setDatabase(float db) { database = db; calculateStats(); }

float Marks::getOperatingSystems() const { return operatingSystems; }
void Marks::setOperatingSystems(float os) { operatingSystems = os; calculateStats(); }

float Marks::getTotalMarks() const { return totalMarks; }
float Marks::getAverage() const { return average; }
float Marks::getPercentage() const { return percentage; }
std::string Marks::getGrade() const { return grade; }
float Marks::getCGPA() const { return cgpa; }

void Marks::calculateStats() {
    totalMarks = mathematics + programming + dataStructures + database + operatingSystems;
    average = totalMarks / 5.0f;
    percentage = (totalMarks / 500.0f) * 100.0f;
    grade = calculateGrade(percentage);
    cgpa = calculateCGPA(percentage);
}

std::string Marks::calculateGrade(float pct) const {
    if (pct >= 90.0f) return "A+";
    if (pct >= 80.0f) return "A";
    if (pct >= 70.0f) return "B";
    if (pct >= 60.0f) return "C";
    if (pct >= 50.0f) return "D";
    return "F";
}

float Marks::calculateCGPA(float pct) const {
    float calculated = pct / 10.0f;
    if (calculated > 10.0f) return 10.0f;
    if (calculated < 0.0f) return 0.0f;
    return calculated;
}

void Marks::display() const {
    std::cout << std::left << std::setw(25) << "Mathematics:" << mathematics << "\n";
    std::cout << std::left << std::setw(25) << "Programming:" << programming << "\n";
    std::cout << std::left << std::setw(25) << "Data Structures:" << dataStructures << "\n";
    std::cout << std::left << std::setw(25) << "Database:" << database << "\n";
    std::cout << std::left << std::setw(25) << "Operating Systems:" << operatingSystems << "\n";
    std::cout << std::left << std::setw(25) << "Total Marks:" << totalMarks << " / 500\n";
    std::cout << std::left << std::setw(25) << "Average Marks:" << std::fixed << std::setprecision(2) << average << "\n";
    std::cout << std::left << std::setw(25) << "Percentage:" << percentage << "%\n";
    std::cout << std::left << std::setw(25) << "Grade:" << grade << "\n";
    std::cout << std::left << std::setw(25) << "CGPA:" << cgpa << "\n";
}

void Marks::serialize(std::ostream& os) const {
    os.write(reinterpret_cast<const char*>(&mathematics), sizeof(mathematics));
    os.write(reinterpret_cast<const char*>(&programming), sizeof(programming));
    os.write(reinterpret_cast<const char*>(&dataStructures), sizeof(dataStructures));
    os.write(reinterpret_cast<const char*>(&database), sizeof(database));
    os.write(reinterpret_cast<const char*>(&operatingSystems), sizeof(operatingSystems));
    os.write(reinterpret_cast<const char*>(&totalMarks), sizeof(totalMarks));
    os.write(reinterpret_cast<const char*>(&average), sizeof(average));
    os.write(reinterpret_cast<const char*>(&percentage), sizeof(percentage));
    
    size_t size = grade.size();
    os.write(reinterpret_cast<const char*>(&size), sizeof(size));
    os.write(grade.data(), size);
    
    os.write(reinterpret_cast<const char*>(&cgpa), sizeof(cgpa));
}

void Marks::deserialize(std::istream& is) {
    is.read(reinterpret_cast<char*>(&mathematics), sizeof(mathematics));
    is.read(reinterpret_cast<char*>(&programming), sizeof(programming));
    is.read(reinterpret_cast<char*>(&dataStructures), sizeof(dataStructures));
    is.read(reinterpret_cast<char*>(&database), sizeof(database));
    is.read(reinterpret_cast<char*>(&operatingSystems), sizeof(operatingSystems));
    is.read(reinterpret_cast<char*>(&totalMarks), sizeof(totalMarks));
    is.read(reinterpret_cast<char*>(&average), sizeof(average));
    is.read(reinterpret_cast<char*>(&percentage), sizeof(percentage));
    
    size_t size = 0;
    is.read(reinterpret_cast<char*>(&size), sizeof(size));
    grade.resize(size);
    is.read(&grade[0], size);
    
    is.read(reinterpret_cast<char*>(&cgpa), sizeof(cgpa));
}
