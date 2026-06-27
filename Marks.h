#ifndef MARKS_H
#define MARKS_H

#include <iostream>
#include <string>

class Marks {
private:
    float mathematics;
    float programming;
    float dataStructures;
    float database;
    float operatingSystems;
    
    float totalMarks;
    float average;
    float percentage;
    std::string grade;
    float cgpa;

    void calculateStats();
    std::string calculateGrade(float pct) const;
    float calculateCGPA(float pct) const;

public:
    Marks();
    Marks(float math, float prog, float ds, float db, float os);

    // Getters and Setters
    float getMathematics() const;
    void setMathematics(float math);

    float getProgramming() const;
    void setProgramming(float prog);

    float getDataStructures() const;
    void setDataStructures(float ds);

    float getDatabase() const;
    void setDatabase(float db);

    float getOperatingSystems() const;
    void setOperatingSystems(float os);

    float getTotalMarks() const;
    float getAverage() const;
    float getPercentage() const;
    std::string getGrade() const;
    float getCGPA() const;

    void display() const;

    // Binary Serialization helpers
    void serialize(std::ostream& os) const;
    void deserialize(std::istream& is);
};

#endif // MARKS_H
