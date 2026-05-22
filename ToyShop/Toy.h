// Core/Toy.h
#pragma once
#include <string>

class Toy {
private:
    int id;
    std::string name;
    std::string category;
    double price;
    int quantity;

public:
    Toy() : id(0), name(""), category(""), price(0), quantity(0) {}

    Toy(int i, const std::string& n, const std::string& cat, double p, int q)
        : id(i), name(n), category(cat), price(p), quantity(q) {
    }

    int getId() const { return id; }
    std::string getName() const { return name; }
    std::string getCategory() const { return category; }
    double getPrice() const { return price; }
    int getQuantity() const { return quantity; }

    void setPrice(double p) { price = p; }
    void setQuantity(int q) { quantity = q; }
    void setName(const std::string& n) { name = n; }
    void setCategory(const std::string& c) { category = c; }
};