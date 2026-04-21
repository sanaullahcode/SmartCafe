#pragma once
#include "Person.h"
#include "Order.h"
#include <vector>
using namespace std;

class Customer : public Person {
private:
    int customerID;
    static int nextCustomerID;
    vector<Order> orderHistory;
    bool isStudent;

public:
    Customer() : Person(""), customerID(0), isStudent(false) {}
    Customer(string n, bool student = false);

    void placeOrder(Order& o);
    void viewOrderHistory() const;
    void displayInfo() const override;

    int getCustomerID() const { return customerID; }
    bool getIsStudent() const { return isStudent; }
    void setIsStudent(bool s) { isStudent = s; }
};
