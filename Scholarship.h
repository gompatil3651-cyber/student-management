#ifndef SCHOLARSHIP_H
#define SCHOLARSHIP_H

#include <iostream>
#include <string>
#include "Marks.h"
#include "Attendance.h"
#include "FeeManager.h"

class Scholarship {
private:
    bool isEligible;
    std::string details;

public:
    Scholarship();
    
    bool getIsEligible() const;
    std::string getDetails() const;
    
    // Automatic eligibility check
    void checkEligibility(const Marks& marks, const Attendance& attendance, const FeeManager& fees);

    void display() const;

    // Binary Serialization helpers
    void serialize(std::ostream& os) const;
    void deserialize(std::istream& is);
};

#endif // SCHOLARSHIP_H
