// Core/Cart.h
#pragma once
#include "Warehouse.h"
#include <vector>
#include <iomanip>
#include <sstream>
#include <ctime>
#include "User.h"

struct CartItem {
    int id;
    std::string name;
    double price;
    int quantity;

    CartItem(int i, const std::string& n, double p, int q)
        : id(i), name(n), price(p), quantity(q) {
    }
};

class Cart {
private:
    std::vector<CartItem> items;
    Warehouse* warehouse;
    int nextOrderNumber = 1000;

public:
    Cart(Warehouse* w) : warehouse(w) {}

    bool addItem(int id, const std::string& name, double price, int quantity) {
        Toy* toy = warehouse->findToyById(id);
        if (!toy || toy->getQuantity() < quantity) return false;

        // Проверяем, есть ли уже такой товар в корзине
        for (auto& item : items) {
            if (item.id == id) {
                item.quantity += quantity;
                warehouse->updateQuantity(id, -quantity);
                return true;
            }
        }

        items.push_back(CartItem(id, name, price, quantity));
        warehouse->updateQuantity(id, -quantity);
        return true;
    }

    bool removeItem(int id) {
        for (auto it = items.begin(); it != items.end(); ++it) {
            if (it->id == id) {
                warehouse->updateQuantity(id, it->quantity);
                items.erase(it);
                return true;
            }
        }
        return false;
    }

    bool updateQuantity(int id, int newQuantity) {
        for (auto& item : items) {
            if (item.id == id) {
                int delta = item.quantity - newQuantity;
                if (warehouse->updateQuantity(id, delta)) {
                    item.quantity = newQuantity;
                    return true;
                }
                return false;
            }
        }
        return false;
    }

    double getTotal() const {
        double total = 0;
        for (const auto& item : items) {
            total += item.price * item.quantity;
        }
        return total;
    }

    bool isEmpty() const { return items.empty(); }
    const std::vector<CartItem>& getItems() const { return items; }

    void clear() {
        for (const auto& item : items) {
            warehouse->updateQuantity(item.id, item.quantity);
        }
        items.clear();
    }

    std::string generateReceipt(const User& user, int orderNum) {
        std::stringstream ss;

        ss << "\n==================== ЧЕК ДЛЯ ОПЛАТЫ ====================\n\n";
        ss << "НОМЕР ЗАКАЗА: " << orderNum << "\n";
        ss << "Покупатель: " << user.getFullName() << " (логин: " << user.getLogin() << ")\n";

        time_t now = time(0);
        ss << "Дата и время: " << ctime(&now);

        ss << "\nТовары:\n\n";
        ss << std::left << std::setw(8) << "ID"
            << std::setw(25) << "Название"
            << std::setw(12) << "Цена"
            << std::setw(10) << "Кол-во"
            << std::setw(12) << "Сумма" << "\n";
        ss << "--------------------------------------------------------\n";

        for (const auto& item : items) {
            ss << std::left << std::setw(8) << item.id
                << std::setw(25) << item.name
                << std::setw(12) << item.price
                << std::setw(10) << item.quantity
                << std::setw(12) << (item.price * item.quantity) << "\n";
        }

        ss << "\nИТОГО: " << getTotal() << " руб.\n\n";
        ss << "=========================================================\n";
        ss << "С данным чеком подойдите на кассу для оплаты.\n";
        ss << "=========================================================\n";

        return ss.str();
    }

    int getNextOrderNumber() { return nextOrderNumber++; }
};