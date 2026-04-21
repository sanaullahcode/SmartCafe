#pragma once
#include "MenuItem.h"
#include "Order.h"
#include <vector>
#include <string>
using namespace std;

class FileHandler {
public:
    static void saveMenu(const vector<MenuItem>& menu, const string& filename = "data/menu.txt");
    static vector<MenuItem> loadMenu(const string& filename = "data/menu.txt");
    static void saveOrderReceipt(const Order& order, const string& customerName, const string& filename = "data/orders.txt");
};
