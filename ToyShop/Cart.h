// Core/Cart.h
#pragma once
#include "Toy.h"
#include "Warehouse.h"
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
#include <ctime>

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
    int nextOrderNumber;

public:
    Cart(Warehouse* w) : warehouse(w), nextOrderNumber(1000) {}

    bool addItem(int id, const std::string& name, double price, int quantity) {
        Toy* toy = warehouse->findToyById(id);
        if (!toy || toy->getQuantity() < quantity) return false;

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

    void checkout() {
        items.clear();
    }

    double getTotal() const {
        double total = 0;
        for (const auto& item : items) {
            total += item.price * item.quantity;
        }
        return total;
    }

    bool isEmpty() const {
        return items.empty();
    }

    const std::vector<CartItem>& getItems() const {
        return items;
    }

    int getItemsCount() const {
        return (int)items.size();
    }

    void clear() {
        for (const auto& item : items) {
            warehouse->updateQuantity(item.id, item.quantity);
        }
        items.clear();
    }

    int getNextOrderNumber() {
        return nextOrderNumber++;
    }

    // Устаревший метод (для обратной совместимости)
    std::string generateReceipt(const std::string& customerName, const std::string& customerLogin) {
        int orderNum = getNextOrderNumber();
        return generateReceipt(customerName, customerLogin, orderNum);
    }

    // Новый метод с указанием номера заказа
    std::string generateReceipt(const std::string& customerName, const std::string& customerLogin, int orderNum) {
        std::stringstream ss;

        ss << "\n==================== ЧЕК ДЛЯ ОПЛАТЫ ====================\n\n";
        ss << "НОМЕР ЗАКАЗА: " << orderNum << "\n";
        ss << "Покупатель: " << customerName << " (логин: " << customerLogin << ")\n";

        time_t now = time(nullptr);
        ss << "Дата и время: " << ctime(&now);

        ss << "\nТовары:\n\n";
        ss << std::left << std::setw(8) << "ID"
            << std::setw(25) << "Название"
            << std::setw(12) << "Цена"
            << std::setw(10) << "Кол-во"
            << std::setw(12) << "Сумма" << "\n";
        ss << "--------------------------------------------------------\n";

        double total = 0;
        for (const auto& item : items) {
            double sum = item.price * item.quantity;
            total += sum;
            ss << std::left << std::setw(8) << item.id
                << std::setw(25) << item.name
                << std::setw(12) << item.price
                << std::setw(10) << item.quantity
                << std::setw(12) << sum << "\n";
        }

        ss << "\nИТОГО: " << total << " руб.\n\n";
        ss << "=========================================================\n";
        ss << "С данным чеком подойдите на кассу для оплаты.\n";
        ss << "=========================================================\n";

        return ss.str();
    }
};