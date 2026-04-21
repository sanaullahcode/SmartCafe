#include "../include/Staff.h"
#include <iostream>
#include <iomanip>
#include <limits>
using namespace std;

Staff::Staff(string n, string user, string pass, string r)
    : Person(n), username(user), password(pass), role(r) {}

bool Staff::login(string user, string pass) const {
    return (username == user && password == pass);
}

void Staff::displayInfo() const {
    cout << "  Staff Name : " << name << "\n";
    cout << "  Role       : " << role << "\n";
}

void Staff::addMenuItem(vector<MenuItem>& menu) {
    string name, category;
    double price;

    cout << "  Enter item name     : ";
    cin.ignore();
    getline(cin, name);

    cout << "  Enter category (Drinks/Fast Food/Desserts): ";
    getline(cin, category);

    cout << "  Enter price (Rs.)   : ";
    while (!(cin >> price) || price <= 0) {
        cout << "  Invalid price! Enter again: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    menu.push_back(MenuItem(name, price, category));
    cout << "  '" << name << "' added to menu successfully!\n";
}

void Staff::removeMenuItem(vector<MenuItem>& menu) {
    string name;
    cout << "  Enter item name to remove: ";
    cin.ignore();
    getline(cin, name);

    for (auto it = menu.begin(); it != menu.end(); ++it) {
        if (it->getName() == name) {
            menu.erase(it);
            cout << "  '" << name << "' removed from menu!\n";
            return;
        }
    }
    throw runtime_error("Item '" + name + "' not found in menu!");
}

void Staff::updateMenuItem(vector<MenuItem>& menu) {
    string name;
    cout << "  Enter item name to update: ";
    cin.ignore();
    getline(cin, name);

    for (auto& item : menu) {
        if (item.getName() == name) {
            double newPrice;
            cout << "  Current price: Rs. " << item.getPrice() << "\n";
            cout << "  Enter new price: ";
            while (!(cin >> newPrice) || newPrice <= 0) {
                cout << "  Invalid! Enter again: ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            item.setPrice(newPrice);
            cout << "  Price updated successfully!\n";
            return;
        }
    }
    throw runtime_error("Item '" + name + "' not found in menu!");
}

void Staff::manageMenu(vector<MenuItem>& menu) {
    int choice;
    do {
        cout << "\n  ---- Menu Management ----\n";
        cout << "  1. Add Item\n";
        cout << "  2. Remove Item\n";
        cout << "  3. Update Item Price\n";
        cout << "  4. Back\n";
        cout << "  Choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "  Invalid input!\n";
            continue;
        }

        try {
            if (choice == 1) addMenuItem(menu);
            else if (choice == 2) removeMenuItem(menu);
            else if (choice == 3) updateMenuItem(menu);
        } catch (exception& e) {
            cout << "  Error: " << e.what() << "\n";
        }
    } while (choice != 4);
}

// Bonus: Login system with username/password - Sana Ullah
