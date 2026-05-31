// Core/Warehouse.h
#pragma once
#include "Toy.h"
#include <vector>
#include <fstream>
#include <sstream>
#include <string>

class Warehouse {
private:
    std::vector<Toy> toys;
    const std::string toysFile = "toys.txt";

    int getNextId() {
        int maxId = 0;
        for (const auto& toy : toys) {
            if (toy.getId() > maxId) maxId = toy.getId();
        }
        return maxId + 1;
    }

public:
    bool loadToys() {
        std::ifstream file(toysFile);
        if (!file.is_open()) {
            createDefaultToys();
            return true;
        }

        toys.clear();
        std::string line;
        while (std::getline(file, line)) {
            if (line.empty()) continue;

            std::stringstream ss(line);
            std::string id, name, category, price, quantity;

            std::getline(ss, id, '|');
            std::getline(ss, name, '|');
            std::getline(ss, category, '|');
            std::getline(ss, price, '|');
            std::getline(ss, quantity, '|');

            // Проверка на пустые значения
            if (id.empty() || name.empty() || category.empty() || price.empty() || quantity.empty()) {
                continue;
            }

            try {
                int idInt = std::stoi(id);
                double priceDouble = std::stod(price);
                int quantityInt = std::stoi(quantity);

                toys.push_back(Toy(idInt, name, category, priceDouble, quantityInt));
            }
            catch (...) {
                // Пропускаем некорректную строку
                continue;
            }
        }
        file.close();

        if (toys.empty()) {
            createDefaultToys();
        }
        return true;
    }

    void createDefaultToys() {
        toys.clear();
        toys.push_back(Toy(1, "LEGO City", "Constructor", 119.99, 10));
        toys.push_back(Toy(2, "Barbie Dreamhouse", "Doll", 12.5, 5));
        toys.push_back(Toy(3, "Hot Wheels Track Set", "Car", 90, 15));
        toys.push_back(Toy(4, "Soft Bear Teddy", "Soft Toy", 13, 8));
        toys.push_back(Toy(5, "Animal Puzzle", "Puzzle", 25, 20));
        toys.push_back(Toy(6, "Mega Blocks Constructor", "Constructor", 67, 7));
        saveToys();
    }

    bool saveToys() {
        std::ofstream file(toysFile);
        if (!file.is_open()) return false;

        for (const auto& toy : toys) {
            file << toy.getId() << "|"
                << toy.getName() << "|"
                << toy.getCategory() << "|"
                << toy.getPrice() << "|"
                << toy.getQuantity() << "\n";
        }
        file.close();
        return true;
    }

    std::vector<Toy> getAllToys() {
        return toys;
    }

    Toy* findToyById(int id) {
        for (auto& toy : toys) {
            if (toy.getId() == id) return &toy;
        }
        return nullptr;
    }

    bool addToy(const std::string& name, const std::string& category,
        double price, int quantity) {
        toys.push_back(Toy(getNextId(), name, category, price, quantity));
        saveToys();
        return true;
    }

    bool deleteToy(int id) {
        for (auto it = toys.begin(); it != toys.end(); ++it) {
            if (it->getId() == id) {
                toys.erase(it);
                saveToys();
                return true;
            }
        }
        return false;
    }

    bool updatePrice(int id, double newPrice) {
        Toy* toy = findToyById(id);
        if (toy) {
            toy->setPrice(newPrice);
            saveToys();
            return true;
        }
        return false;
    }

    bool updateQuantity(int id, int delta) {
        Toy* toy = findToyById(id);
        if (toy && toy->getQuantity() + delta >= 0) {
            toy->setQuantity(toy->getQuantity() + delta);
            saveToys();
            return true;
        }
        return false;
    }
};