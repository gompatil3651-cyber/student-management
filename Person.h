#ifndef PERSON_H
#define PERSON_H

#include <string>
#include <iostream>

// Abstract base class representing a Person
class Person {
protected:
    std::string name;
    int age;
    std::string gender;
    std::string email;
    std::string phone;
    std::string address;

public:
    Person();
    Person(const std::string& name, int age, const std::string& gender,
           const std::string& email, const std::string& phone, const std::string& address);
    virtual ~Person();

    // Getters and Setters
    void setName(const std::string& name);
    std::string getName() const;

    void setAge(int age);
    int getAge() const;

    void setGender(const std::string& gender);
    std::string getGender() const;

    void setEmail(const std::string& email);
    std::string getEmail() const;

    void setPhone(const std::string& phone);
    std::string getPhone() const;

    void setAddress(const std::string& address);
    std::string getAddress() const;

    // Pure virtual function for runtime polymorphism
    virtual void displayDetails() const = 0;
};

// Derived class representing an Admin
class Admin : public Person {
private:
    std::string username;
    std::string password;

public:
    Admin();
    Admin(const std::string& name, int age, const std::string& gender,
          const std::string& email, const std::string& phone, const std::string& address,
          const std::string& username, const std::string& password);

    std::string getUsername() const;
    std::string getPassword() const;
    bool checkPassword(const std::string& pass) const;

    // Override displayDetails
    void displayDetails() const override;
};

#endif // PERSON_H
