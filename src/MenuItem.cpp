#include "../include/MenuItem.h"
#include <iostream>
#include <iomanip>
using namespace std;

MenuItem::MenuItem(string n, double p, string c)
    : name(n), price(p), category(c) {}

void MenuItem::display() const {
    cout << left << setw(20) << name
         << setw(15) << category
         << "Rs. " << fixed << setprecision(2) << price << endl;
}
