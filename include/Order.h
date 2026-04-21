#pragma once
#include "MenuItem.h"
#include <vector>
#include <string>
using namespace std;

class Order {
private:
    vector<MenuItem> items;
    vector<int> quantities;
    int orderID;
    static int nextID;

public:
    Order();

    void addItem(MenuItem item, int qty);
    void removeItem(string itemName);

    double calculateSubtotal() const;
    double calculateTax() const;
    double calculateTotal() const;

    void displayReceipt() const;
    void displayItems() const;

    bool isEmpty() const { return items.empty(); }
    int getOrderID() const { return orderID; }
    vector<MenuItem> getItems() const { return items; }
    vector<int> getQuantities() const { return quantities; }
};
