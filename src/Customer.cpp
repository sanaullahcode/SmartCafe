#include "../include/Customer.h"
#include <iostream>
#include <iomanip>
using namespace std;

int Customer::nextCustomerID = 1;

Customer::Customer(string n, bool student)
    : Person(n), isStudent(student) {
    customerID = nextCustomerID++;
}

void Customer::placeOrder(Order& o) {
    orderHistory.push_back(o);
    cout << "  Order #" << o.getOrderID() << " placed successfully for " << name << "!\n";
}

void Customer::viewOrderHistory() const {
    if (orderHistory.empty()) {
        cout << "  No order history found for " << name << ".\n";
        return;
    }
    cout << "\n  === Order History for " << name << " (ID: " << customerID << ") ===\n";
    for (const auto& order : orderHistory) {
        order.displayReceipt();
    }
}

void Customer::displayInfo() const {
    cout << "  Customer Name : " << name << "\n";
    cout << "  Customer ID   : " << customerID << "\n";
    cout << "  Student       : " << (isStudent ? "Yes (10% discount eligible)" : "No") << "\n";
    cout << "  Orders Placed : " << orderHistory.size() << "\n";
}

// Bonus: Student discount (10%) implemented - Shahid Nawaz
