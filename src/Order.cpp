#include "../include/Order.h"
#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <algorithm>
using namespace std;

int Order::nextID = 1000;

Order::Order() {
    orderID = nextID++;
}

void Order::addItem(MenuItem item, int qty) {
    if (qty <= 0) throw invalid_argument("Quantity must be greater than 0!");

    // If item already exists, increase quantity
    for (int i = 0; i < (int)items.size(); i++) {
        if (items[i].getName() == item.getName()) {
            quantities[i] += qty;
            return;
        }
    }
    items.push_back(item);
    quantities.push_back(qty);
}

void Order::removeItem(string itemName) {
    for (int i = 0; i < (int)items.size(); i++) {
        if (items[i].getName() == itemName) {
            items.erase(items.begin() + i);
            quantities.erase(quantities.begin() + i);
            cout << "  '" << itemName << "' removed from order.\n";
            return;
        }
    }
    throw runtime_error("Item '" + itemName + "' not found in order!");
}

double Order::calculateSubtotal() const {
    double subtotal = 0.0;
    for (int i = 0; i < (int)items.size(); i++) {
        subtotal += items[i].getPrice() * quantities[i];
    }
    return subtotal;
}

double Order::calculateTax() const {
    return calculateSubtotal() * 0.05;
}

double Order::calculateTotal() const {
    return calculateSubtotal() + calculateTax();
}

void Order::displayItems() const {
    if (items.empty()) {
        cout << "  (Order is empty)\n";
        return;
    }
    cout << left << setw(20) << "Item" << setw(6) << "Qty" << "Price\n";
    cout << string(40, '-') << "\n";
    for (int i = 0; i < (int)items.size(); i++) {
        cout << left << setw(20) << items[i].getName()
             << setw(6) << quantities[i]
             << "Rs. " << fixed << setprecision(2)
             << (items[i].getPrice() * quantities[i]) << "\n";
    }
}

void Order::displayReceipt() const {
    if (items.empty()) throw runtime_error("Cannot print receipt: Order is empty!");

    cout << "\n";
    cout << "  ====================================\n";
    cout << "         *** SMART CAFE ***\n";
    cout << "  ====================================\n";
    cout << "  Order ID: #" << orderID << "\n";
    cout << "  ------------------------------------\n";
    cout << left << setw(20) << "  Item" << setw(6) << "Qty" << "Price\n";
    cout << "  ------------------------------------\n";

    for (int i = 0; i < (int)items.size(); i++) {
        cout << "  " << left << setw(18) << items[i].getName()
             << setw(6) << quantities[i]
             << "Rs. " << fixed << setprecision(2)
             << (items[i].getPrice() * quantities[i]) << "\n";
    }

    cout << "  ------------------------------------\n";
    cout << "  Subtotal:       Rs. " << fixed << setprecision(2) << calculateSubtotal() << "\n";
    cout << "  Tax (5%):       Rs. " << fixed << setprecision(2) << calculateTax() << "\n";
    cout << "  ------------------------------------\n";
    cout << "  TOTAL:          Rs. " << fixed << setprecision(2) << calculateTotal() << "\n";
    cout << "  ====================================\n";
    cout << "     Thank you for visiting Smart Cafe!\n";
    cout << "  ====================================\n\n";
}

// Exception handling verified and tested - Hasna Ishtiaq
