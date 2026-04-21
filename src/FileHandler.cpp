#include "../include/FileHandler.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <stdexcept>
#include <iomanip>
using namespace std;

void FileHandler::saveMenu(const vector<MenuItem>& menu, const string& filename) {
    ofstream file(filename);
    if (!file.is_open()) throw runtime_error("Could not open file: " + filename);

    for (const auto& item : menu) {
        file << item.getName() << "," << item.getPrice() << "," << item.getCategory() << "\n";
    }
    file.close();
    cout << "  Menu saved to '" << filename << "' successfully.\n";
}

vector<MenuItem> FileHandler::loadMenu(const string& filename) {
    vector<MenuItem> menu;
    ifstream file(filename);

    if (!file.is_open()) {
        cout << "  [Info] No saved menu found. Starting fresh.\n";
        return menu;
    }

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string name, priceStr, category;

        getline(ss, name, ',');
        getline(ss, priceStr, ',');
        getline(ss, category, ',');

        try {
            double price = stod(priceStr);
            menu.push_back(MenuItem(name, price, category));
        } catch (...) {
            cout << "  [Warning] Skipping invalid line in menu file.\n";
        }
    }
    file.close();
    cout << "  Menu loaded from '" << filename << "' (" << menu.size() << " items).\n";
    return menu;
}

void FileHandler::saveOrderReceipt(const Order& order, const string& customerName, const string& filename) {
    ofstream file(filename, ios::app);
    if (!file.is_open()) throw runtime_error("Could not open file: " + filename);

    file << "====================================\n";
    file << "       SMART CAFE - ORDER RECEIPT\n";
    file << "====================================\n";
    file << "Customer : " << customerName << "\n";
    file << "Order ID : #" << order.getOrderID() << "\n";
    file << "------------------------------------\n";
    file << left << setw(20) << "Item" << setw(6) << "Qty" << "Price\n";
    file << "------------------------------------\n";

    auto items = order.getItems();
    auto qtys = order.getQuantities();
    for (int i = 0; i < (int)items.size(); i++) {
        file << left << setw(20) << items[i].getName()
             << setw(6) << qtys[i]
             << "Rs. " << fixed << setprecision(2)
             << (items[i].getPrice() * qtys[i]) << "\n";
    }

    file << "------------------------------------\n";
    file << "Subtotal :  Rs. " << fixed << setprecision(2) << order.calculateSubtotal() << "\n";
    file << "Tax (5%) :  Rs. " << fixed << setprecision(2) << order.calculateTax() << "\n";
    file << "TOTAL    :  Rs. " << fixed << setprecision(2) << order.calculateTotal() << "\n";
    file << "====================================\n\n";
    file.close();
    cout << "  Receipt saved to '" << filename << "'.\n";
}
