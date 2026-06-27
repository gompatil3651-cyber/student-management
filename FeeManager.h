#ifndef FEEMANAGER_H
#define FEEMANAGER_H

#include <iostream>
#include <string>

class FeeManager {
private:
    float totalFee;
    float paidFee;
    float remainingFee;
    std::string paymentDate;
    std::string paymentStatus; // "Paid" or "Pending"

public:
    FeeManager();
    FeeManager(float total, float paid, const std::string& date);

    float getTotalFee() const;
    void setTotalFee(float total);

    float getPaidFee() const;
    void setPaidFee(float paid);

    float getRemainingFee() const;
    std::string getPaymentDate() const;
    void setPaymentDate(const std::string& date);

    std::string getPaymentStatus() const;
    void recordPayment(float amount, const std::string& date);

    void display() const;

    // Binary Serialization helpers
    void serialize(std::ostream& os) const;
    void deserialize(std::istream& is);
};

#endif // FEEMANAGER_H
