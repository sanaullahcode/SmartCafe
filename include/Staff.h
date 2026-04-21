#pragma once
#include "Person.h"
#include "MenuItem.h"
#include <vector>
#include <string>
using namespace std;

class Staff : public Person {
private:
    string username;
    string password;
    string role; // "admin" or "staff"

public:
    Staff() : Person(""), username(""), password(""), role("staff") {}
    Staff(string n, string user, string pass, string r = "staff");

    bool login(string user, string pass) const;

    void manageMenu(vector<MenuItem>& menu);
    void addMenuItem(vector<MenuItem>& menu);
    void removeMenuItem(vector<MenuItem>& menu);
    void updateMenuItem(vector<MenuItem>& menu);

    void displayInfo() const override;
    string getRole() const { return role; }
};
