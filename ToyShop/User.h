// Core/User.h
#pragma once
#include <string>

class User {
private:
    int id;
    std::string lastName;
    std::string firstName;
    std::string login;
    std::string password;
    std::string role;

public:
    User(int i, const std::string& lName, const std::string& fName,
        const std::string& log, const std::string& pass, const std::string& r)
        : id(i), lastName(lName), firstName(fName), login(log), password(pass), role(r) {
    }

    int getId() const { return id; }
    std::string getLastName() const { return lastName; }
    std::string getFirstName() const { return firstName; }
    std::string getLogin() const { return login; }
    std::string getPassword() const { return password; }
    std::string getRole() const { return role; }

    std::string getFullName() const {
        return lastName + " " + firstName;
    }
};