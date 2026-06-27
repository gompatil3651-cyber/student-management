#include "Person.h"
#include <iostream>
#include <iomanip>

// ==========================================
// Person Implementation
// ==========================================

Person::Person() : age(0) {}

Person::Person(const std::string& name, int age, const std::string& gender,
               const std::string& email, const std::string& phone, const std::string& address)
    : name(name), age(age), gender(gender), email(email), phone(phone), address(address) {}

Person::~Person() {}

void Person::setName(const std::string& n) { name = n; }
std::string Person::getName() const { return name; }

void Person::setAge(int a) { age = a; }
int Person::getAge() const { return age; }

void Person::setGender(const std::string& g) { gender = g; }
std::string Person::getGender() const { return gender; }

void Person::setEmail(const std::string& e) { email = e; }
std::string Person::getEmail() const { return email; }

void Person::setPhone(const std::string& p) { phone = p; }
std::string Person::getPhone() const { return phone; }

void Person::setAddress(const std::string& addr) { address = addr; }
std::string Person::getAddress() const { return address; }


// ==========================================
// Admin Implementation
// ==========================================

Admin::Admin() : Person() {}

Admin::Admin(const std::string& name, int age, const std::string& gender,
             const std::string& email, const std::string& phone, const std::string& address,
             const std::string& username, const std::string& password)
    : Person(name, age, gender, email, phone, address), username(username), password(password) {}

std::string Admin::getUsername() const { return username; }
std::string Admin::getPassword() const { return password; }

bool Admin::checkPassword(const std::string& pass) const {
    return password == pass;
}

void Admin::displayDetails() const {
    std::cout << "==========================================\n";
    std::cout << "               ADMIN PROFILE              \n";
    std::cout << "==========================================\n";
    std::cout << std::left << std::setw(15) << "Name:" << name << "\n";
    std::cout << std::left << std::setw(15) << "Age:" << age << "\n";
    std::cout << std::left << std::setw(15) << "Gender:" << gender << "\n";
    std::cout << std::left << std::setw(15) << "Email:" << email << "\n";
    std::cout << std::left << std::setw(15) << "Phone:" << phone << "\n";
    std::cout << std::left << std::setw(15) << "Address:" << address << "\n";
    std::cout << std::left << std::setw(15) << "Username:" << username << "\n";
    std::cout << "==========================================\n";
}
