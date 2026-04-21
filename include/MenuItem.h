#pragma once
#include <string>
using namespace std;

class MenuItem {
private:
    string name;
    double price;
    string category;

public:
    MenuItem() : name(""), price(0.0), category("") {}
    MenuItem(string n, double p, string c);

    string getName() const { return name; }
    double getPrice() const { return price; }
    string getCategory() const { return category; }

    void setPrice(double p) { price = p; }
    void setCategory(string c) { category = c; }

    void display() const;
};
