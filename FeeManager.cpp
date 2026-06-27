#include "FeeManager.h"
#include <iomanip>

FeeManager::FeeManager() 
    : totalFee(0.0f), paidFee(0.0f), remainingFee(0.0f), paymentDate("N/A"), paymentStatus("Pending") {}

FeeManager::FeeManager(float total, float paid, const std::string& date)
    : totalFee(total), paidFee(paid), paymentDate(date) {
    remainingFee = totalFee - paidFee;
    if (remainingFee <= 0) {
        remainingFee = 0.0f;
        paymentStatus = "Paid";
    } else {
        paymentStatus = "Pending";
    }
}

float FeeManager::getTotalFee() const { return totalFee; }
void FeeManager::setTotalFee(float total) {
    totalFee = total;
    remainingFee = totalFee - paidFee;
    if (remainingFee <= 0) {
        remainingFee = 0.0f;
        paymentStatus = "Paid";
    } else {
        paymentStatus = "Pending";
    }
}

float FeeManager::getPaidFee() const { return paidFee; }
void FeeManager::setPaidFee(float paid) {
    paidFee = paid;
    remainingFee = totalFee - paidFee;
    if (remainingFee <= 0) {
        remainingFee = 0.0f;
        paymentStatus = "Paid";
    } else {
        paymentStatus = "Pending";
    }
}

float FeeManager::getRemainingFee() const { return remainingFee; }

std::string FeeManager::getPaymentDate() const { return paymentDate; }
void FeeManager::setPaymentDate(const std::string& date) { paymentDate = date; }

std::string FeeManager::getPaymentStatus() const { return paymentStatus; }

void FeeManager::recordPayment(float amount, const std::string& date) {
    paidFee += amount;
    paymentDate = date;
    remainingFee = totalFee - paidFee;
    if (remainingFee <= 0) {
        remainingFee = 0.0f;
        paymentStatus = "Paid";
    } else {
        paymentStatus = "Pending";
    }
}

void FeeManager::display() const {
    std::cout << std::left << std::setw(25) << "Total Fee:" << totalFee << "\n";
    std::cout << std::left << std::setw(25) << "Paid Fee:" << paidFee << "\n";
    std::cout << std::left << std::setw(25) << "Remaining Fee:" << remainingFee << "\n";
    std::cout << std::left << std::setw(25) << "Payment Date:" << paymentDate << "\n";
    std::cout << std::left << std::setw(25) << "Payment Status:" << paymentStatus << "\n";
}

void FeeManager::serialize(std::ostream& os) const {
    os.write(reinterpret_cast<const char*>(&totalFee), sizeof(totalFee));
    os.write(reinterpret_cast<const char*>(&paidFee), sizeof(paidFee));
    os.write(reinterpret_cast<const char*>(&remainingFee), sizeof(remainingFee));
    
    size_t dateSize = paymentDate.size();
    os.write(reinterpret_cast<const char*>(&dateSize), sizeof(dateSize));
    os.write(paymentDate.data(), dateSize);
    
    size_t statusSize = paymentStatus.size();
    os.write(reinterpret_cast<const char*>(&statusSize), sizeof(statusSize));
    os.write(paymentStatus.data(), statusSize);
}

void FeeManager::deserialize(std::istream& is) {
    is.read(reinterpret_cast<char*>(&totalFee), sizeof(totalFee));
    is.read(reinterpret_cast<char*>(&paidFee), sizeof(paidFee));
    is.read(reinterpret_cast<char*>(&remainingFee), sizeof(remainingFee));
    
    size_t dateSize = 0;
    is.read(reinterpret_cast<char*>(&dateSize), sizeof(dateSize));
    paymentDate.resize(dateSize);
    is.read(&paymentDate[0], dateSize);
    
    size_t statusSize = 0;
    is.read(reinterpret_cast<char*>(&statusSize), sizeof(statusSize));
    paymentStatus.resize(statusSize);
    is.read(&paymentStatus[0], statusSize);
}
