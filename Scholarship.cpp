#include "Scholarship.h"
#include <iomanip>

Scholarship::Scholarship() : isEligible(false), details("Not Evaluated") {}

bool Scholarship::getIsEligible() const { return isEligible; }
std::string Scholarship::getDetails() const { return details; }

void Scholarship::checkEligibility(const Marks& marks, const Attendance& attendance, const FeeManager& fees) {
    isEligible = true;
    details = "Eligible: ";

    bool lowCGPA = marks.getCGPA() < 8.0f;
    bool lowAttendance = attendance.getAttendancePercentage() < 75.0f;
    bool pendingFees = fees.getRemainingFee() > 0.0f;

    if (lowCGPA || lowAttendance || pendingFees) {
        isEligible = false;
        details = "Not Eligible: ";
        if (lowCGPA) {
            details += "CGPA below 8.0 (" + std::to_string(marks.getCGPA()).substr(0, 4) + "). ";
        }
        if (lowAttendance) {
            details += "Attendance below 75% (" + std::to_string(attendance.getAttendancePercentage()).substr(0, 5) + "%). ";
        }
        if (pendingFees) {
            details += "Pending fees exist (Remaining: " + std::to_string(fees.getRemainingFee()).substr(0, 7) + "). ";
        }
    } else {
        details += "Meets all criteria (CGPA: " + std::to_string(marks.getCGPA()).substr(0, 4) 
                 + ", Attendance: " + std::to_string(attendance.getAttendancePercentage()).substr(0, 5) 
                 + "%, Fees: Paid).";
    }
}

void Scholarship::display() const {
    std::cout << std::left << std::setw(25) << "Scholarship Eligibility:" << (isEligible ? "ELIGIBLE" : "NOT ELIGIBLE") << "\n";
    std::cout << std::left << std::setw(25) << "Eligibility Details:" << details << "\n";
}

void Scholarship::serialize(std::ostream& os) const {
    os.write(reinterpret_cast<const char*>(&isEligible), sizeof(isEligible));
    
    size_t detailsSize = details.size();
    os.write(reinterpret_cast<const char*>(&detailsSize), sizeof(detailsSize));
    os.write(details.data(), detailsSize);
}

void Scholarship::deserialize(std::istream& is) {
    is.read(reinterpret_cast<char*>(&isEligible), sizeof(isEligible));
    
    size_t detailsSize = 0;
    is.read(reinterpret_cast<char*>(&detailsSize), sizeof(detailsSize));
    details.resize(detailsSize);
    is.read(&details[0], detailsSize);
}
