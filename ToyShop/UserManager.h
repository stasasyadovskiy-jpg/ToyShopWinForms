// Core/UserManager.h
#pragma once
#include "User.h"
#include <vector>
#include <fstream>
#include <sstream>
#include <iostream>

class UserManager {
private:
    std::vector<User> users;
    const std::string usersFile = "users.txt";
    int nextId = 1;

    int getNextId() {
        int maxId = 0;
        for (const auto& user : users) {
            if (user.getId() > maxId) maxId = user.getId();
        }
        return maxId + 1;
    }

public:
    bool loadUsers() {
        std::ifstream file(usersFile);
        if (!file.is_open()) return false;

        users.clear();
        std::string line;
        while (std::getline(file, line)) {
            std::stringstream ss(line);
            std::string id, lastName, firstName, login, password, role;

            std::getline(ss, id, '|');
            std::getline(ss, lastName, '|');
            std::getline(ss, firstName, '|');
            std::getline(ss, login, '|');
            std::getline(ss, password, '|');
            std::getline(ss, role, '|');

            users.push_back(User(std::stoi(id), lastName, firstName, login, password, role));
        }
        file.close();
        return true;
    }

    bool saveUsers() {
        std::ofstream file(usersFile);
        if (!file.is_open()) return false;

        for (const auto& user : users) {
            file << user.getId() << "|"
                << user.getLastName() << "|"
                << user.getFirstName() << "|"
                << user.getLogin() << "|"
                << user.getPassword() << "|"
                << user.getRole() << "\n";
        }
        file.close();
        return true;
    }

    bool registerUser(const std::string& lastName, const std::string& firstName,
        const std::string& login, const std::string& password,
        const std::string& role) {
        for (const auto& user : users) {
            if (user.getLogin() == login) return false;
        }

        users.push_back(User(getNextId(), lastName, firstName, login, password, role));
        saveUsers();
        return true;
    }

    User* login(const std::string& login, const std::string& password) {
        for (auto& user : users) {
            if (user.getLogin() == login && user.getPassword() == password) {
                return &user;
            }
        }
        return nullptr;
    }

    bool isAdminExists() {
        for (const auto& user : users) {
            if (user.getRole() == "admin") return true;
        }
        return false;
    }
};