#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <limits>
#include <iomanip>
#include "../include/MenuItem.h"
#include "../include/Order.h"
#include "../include/Customer.h"
#include "../include/Staff.h"
#include "../include/FileHandler.h"
using namespace std;

// ─────────────────────────────────────────────
//  UTILITY FUNCTIONS
// ─────────────────────────────────────────────
void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void displayMenu(const vector<MenuItem>& menu) {
    if (menu.empty()) {
        cout << "\n  [!] Menu is currently empty.\n";
        return;
    }

    cout << "\n  ============================================\n";
    cout << "              *** SMART CAFE MENU ***\n";
    cout << "  ============================================\n";

    vector<string> categories = {"Drinks", "Fast Food", "Desserts"};
    for (const string& cat : categories) {
        bool hasItems = false;
        for (const auto& item : menu)
            if (item.getCategory() == cat) { hasItems = true; break; }

        if (!hasItems) continue;

        cout << "\n  --- " << cat << " ---\n";
        cout << left << setw(4) << "No."
             << setw(22) << "Item"
             << "Price\n";
        cout << "  " << string(38, '-') << "\n";

        int idx = 1;
        for (const auto& item : menu) {
            if (item.getCategory() == cat) {
                cout << "  " << left << setw(4) << idx++
                     << setw(22) << item.getName()
                     << "Rs. " << fixed << setprecision(2) << item.getPrice() << "\n";
            }
        }
    }

    // Show uncategorized items
    bool shownHeader = false;
    for (const auto& item : menu) {
        string c = item.getCategory();
        if (c != "Drinks" && c != "Fast Food" && c != "Desserts") {
            if (!shownHeader) {
                cout << "\n  --- Other ---\n";
                shownHeader = true;
            }
            cout << "  " << left << setw(26) << item.getName()
                 << "Rs. " << fixed << setprecision(2) << item.getPrice() << "\n";
        }
    }
    cout << "  ============================================\n";
}

void searchAndFilter(const vector<MenuItem>& menu) {
    cout << "\n  1. Search by name\n  2. Filter by category\n  Choice: ";
    int c; cin >> c;

    if (c == 1) {
        string keyword;
        cout << "  Enter search keyword: ";
        clearInput();
        getline(cin, keyword);

        string lower = keyword;
        transform(lower.begin(), lower.end(), lower.begin(), ::tolower);

        bool found = false;
        cout << "\n  --- Search Results ---\n";
        for (const auto& item : menu) {
            string n = item.getName();
            transform(n.begin(), n.end(), n.begin(), ::tolower);
            if (n.find(lower) != string::npos) {
                item.display();
                found = true;
            }
        }
        if (!found) cout << "  No items found matching '" << keyword << "'.\n";

    } else if (c == 2) {
        string cat;
        cout << "  Enter category (Drinks/Fast Food/Desserts): ";
        clearInput();
        getline(cin, cat);

        bool found = false;
        cout << "\n  --- Items in '" << cat << "' ---\n";
        for (const auto& item : menu) {
            if (item.getCategory() == cat) {
                item.display();
                found = true;
            }
        }
        if (!found) cout << "  No items found in category '" << cat << "'.\n";
    } else {
        cout << "  Invalid choice.\n";
    }
}

// ─────────────────────────────────────────────
//  CUSTOMER PANEL
// ─────────────────────────────────────────────
void customerPanel(vector<MenuItem>& menu) {
    string cname;
    cout << "\n  Enter your name: ";
    clearInput();
    getline(cin, cname);

    char studentChoice;
    cout << "  Are you a student? (y/n): ";
    cin >> studentChoice;

    bool isStudent = (studentChoice == 'y' || studentChoice == 'Y');
    Customer customer(cname, isStudent);

    cout << "\n  Welcome, " << cname << "! [ID: " << customer.getCustomerID() << "]\n";
    if (isStudent) cout << "  ** Student discount (10%) will be applied! **\n";

    int choice;
    do {
        cout << "\n  ---- Customer Menu ----\n";
        cout << "  1. View Menu\n";
        cout << "  2. Place New Order\n";
        cout << "  3. View Order History\n";
        cout << "  4. Search / Filter Items\n";
        cout << "  5. My Profile\n";
        cout << "  6. Back to Main Menu\n";
        cout << "  Choice: ";

        if (!(cin >> choice)) {
            clearInput();
            cout << "  Invalid input!\n";
            continue;
        }

        if (choice == 1) {
            displayMenu(menu);

        } else if (choice == 2) {
            if (menu.empty()) {
                cout << "  [!] Menu is empty. Cannot place order.\n";
                continue;
            }
            Order order;
            int orderChoice;
            do {
                cout << "\n  ---- Place Order ----\n";
                cout << "  1. Add Item\n";
                cout << "  2. Remove Item\n";
                cout << "  3. View Current Order\n";
                cout << "  4. Checkout\n";
                cout << "  5. Cancel Order\n";
                cout << "  Choice: ";

                if (!(cin >> orderChoice)) {
                    clearInput();
                    cout << "  Invalid input!\n";
                    continue;
                }

                if (orderChoice == 1) {
                    displayMenu(menu);
                    string itemName;
                    cout << "\n  Enter item name to add: ";
                    clearInput();
                    getline(cin, itemName);

                    bool found = false;
                    for (const auto& m : menu) {
                        if (m.getName() == itemName) {
                            int qty;
                            cout << "  Enter quantity: ";
                            while (!(cin >> qty) || qty <= 0) {
                                clearInput();
                                cout << "  Invalid! Enter again: ";
                            }
                            try {
                                order.addItem(m, qty);
                                cout << "  '" << itemName << "' x" << qty << " added to order.\n";
                            } catch (exception& e) {
                                cout << "  Error: " << e.what() << "\n";
                            }
                            found = true;
                            break;
                        }
                    }
                    if (!found) cout << "  Item not found!\n";

                } else if (orderChoice == 2) {
                    string itemName;
                    cout << "  Enter item name to remove: ";
                    clearInput();
                    getline(cin, itemName);
                    try {
                        order.removeItem(itemName);
                    } catch (exception& e) {
                        cout << "  Error: " << e.what() << "\n";
                    }

                } else if (orderChoice == 3) {
                    cout << "\n  ---- Current Order ----\n";
                    order.displayItems();

                } else if (orderChoice == 4) {
                    try {
                        if (order.isEmpty()) throw runtime_error("Order is empty! Add items first.");
                        order.displayReceipt();

                        if (isStudent) {
                            double discount = order.calculateTotal() * 0.10;
                            double discountedTotal = order.calculateTotal() - discount;
                            cout << "  ** Student Discount (10%): -Rs. " << fixed << setprecision(2) << discount << "\n";
                            cout << "  ** Final Amount After Discount: Rs. " << fixed << setprecision(2) << discountedTotal << "\n\n";
                        }

                        customer.placeOrder(order);
                        try {
                            FileHandler::saveOrderReceipt(order, cname);
                        } catch (exception& e) {
                            cout << "  [Warning] Could not save receipt: " << e.what() << "\n";
                        }
                    } catch (exception& e) {
                        cout << "  Error: " << e.what() << "\n";
                    }

                } else if (orderChoice == 5) {
                    cout << "  Order cancelled.\n";
                }

            } while (orderChoice != 4 && orderChoice != 5);

        } else if (choice == 3) {
            customer.viewOrderHistory();

        } else if (choice == 4) {
            searchAndFilter(menu);

        } else if (choice == 5) {
            cout << "\n";
            customer.displayInfo();

        } else if (choice != 6) {
            cout << "  Invalid choice!\n";
        }

    } while (choice != 6);
}

// ─────────────────────────────────────────────
//  STAFF / ADMIN PANEL
// ─────────────────────────────────────────────
void staffPanel(vector<MenuItem>& menu) {
    // Hardcoded users for demo (bonus login system)
    vector<Staff> staffList = {
        Staff("Admin User", "admin", "admin123", "admin"),
        Staff("Ali Raza",   "ali",   "ali456",   "staff")
    };

    string user, pass;
    cout << "\n  === Staff Login ===\n";
    cout << "  Username: "; cin >> user;
    cout << "  Password: "; cin >> pass;

    Staff* loggedIn = nullptr;
    for (auto& s : staffList) {
        if (s.login(user, pass)) {
            loggedIn = &s;
            break;
        }
    }

    if (!loggedIn) {
        cout << "  [!] Invalid credentials. Access denied.\n";
        return;
    }

    cout << "\n  Login successful! Welcome, ";
    loggedIn->displayInfo();

    int choice;
    do {
        cout << "\n  ---- Staff Panel ----\n";
        cout << "  1. View Menu\n";
        cout << "  2. Manage Menu (Add/Remove/Update)\n";
        cout << "  3. Save Menu to File\n";
        cout << "  4. Search / Filter\n";
        cout << "  5. Back\n";
        cout << "  Choice: ";

        if (!(cin >> choice)) {
            clearInput();
            cout << "  Invalid input!\n";
            continue;
        }

        try {
            if (choice == 1) {
                displayMenu(menu);
            } else if (choice == 2) {
                loggedIn->manageMenu(menu);
            } else if (choice == 3) {
                FileHandler::saveMenu(menu);
            } else if (choice == 4) {
                searchAndFilter(menu);
            } else if (choice != 5) {
                cout << "  Invalid choice!\n";
            }
        } catch (exception& e) {
            cout << "  Error: " << e.what() << "\n";
        }

    } while (choice != 5);
}

// ─────────────────────────────────────────────
//  MAIN
// ─────────────────────────────────────────────
int main() {
    cout << "\n  ====================================\n";
    cout << "      Welcome to SMART CAFE System\n";
    cout << "  ====================================\n";

    // Load menu from file at startup
    vector<MenuItem> menu = FileHandler::loadMenu();

    // Default items if file is empty
    if (menu.empty()) {
        menu.push_back(MenuItem("Coffee",         250.0, "Drinks"));
        menu.push_back(MenuItem("Green Tea",      180.0, "Drinks"));
        menu.push_back(MenuItem("Cold Brew",      300.0, "Drinks"));
        menu.push_back(MenuItem("Mango Shake",    350.0, "Drinks"));
        menu.push_back(MenuItem("Burger",         450.0, "Fast Food"));
        menu.push_back(MenuItem("Club Sandwich",  380.0, "Fast Food"));
        menu.push_back(MenuItem("French Fries",   220.0, "Fast Food"));
        menu.push_back(MenuItem("Chicken Roll",   320.0, "Fast Food"));
        menu.push_back(MenuItem("Chocolate Cake", 280.0, "Desserts"));
        menu.push_back(MenuItem("Brownie",        200.0, "Desserts"));
        menu.push_back(MenuItem("Ice Cream",      150.0, "Desserts"));
        cout << "  Default menu loaded.\n";
    }

    int choice;
    do {
        cout << "\n  ====================================\n";
        cout << "           MAIN MENU\n";
        cout << "  ====================================\n";
        cout << "  1. Customer Portal\n";
        cout << "  2. Staff / Admin Portal\n";
        cout << "  3. View Menu (Quick)\n";
        cout << "  4. Exit\n";
        cout << "  ====================================\n";
        cout << "  Enter choice: ";

        if (!(cin >> choice)) {
            clearInput();
            cout << "  Invalid input! Please enter a number.\n";
            continue;
        }

        try {
            if (choice == 1) {
                customerPanel(menu);
            } else if (choice == 2) {
                staffPanel(menu);
            } else if (choice == 3) {
                displayMenu(menu);
            } else if (choice == 4) {
                // Auto-save menu on exit
                try {
                    FileHandler::saveMenu(menu);
                } catch (exception& e) {
                    cout << "  [Warning] Could not save menu: " << e.what() << "\n";
                }
                cout << "\n  Goodbye! Come again to Smart Cafe. ☕\n\n";
            } else {
                cout << "  Invalid choice! Try again.\n";
            }
        } catch (exception& e) {
            cout << "  Unexpected Error: " << e.what() << "\n";
        }

    } while (choice != 4);

    return 0;
}

// Search and filter feature implemented - Shahid Nawaz
// Smart Cafe v1.0 - Final Tested Build
