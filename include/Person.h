#pragma once
#include <string>
using namespace std;

class Person {
protected:
    string name;
public:
    Person() : name("") {}
    Person(string n) : name(n) {}
    string getName() const { return name; }
    virtual void displayInfo() const;
    virtual ~Person() {}
};
