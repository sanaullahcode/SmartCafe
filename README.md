# Smart Cafe Ordering System 🍵

A full-featured cafe management system built in C++ as part of the Software Construction & Development Lab (5th Semester).

---

## Features

### Customer Features
- Unique Customer ID (auto-generated)
- Place orders with multiple items and quantities
- Remove items from active order
- View formatted receipt with tax calculation
- Order history per session
- **Student Discount** – 10% off for students
- Search menu by name or filter by category

### Staff / Admin Features
- Login system (username + password)
- Add, Remove, Update menu items
- Save menu to file
- Role-based access (admin / staff)

### Menu Management
- Dynamic categorized menu: **Drinks**, **Fast Food**, **Desserts**
- Persistent storage via `data/menu.txt`
- Loads on startup, saves on exit

### Billing System
- Subtotal, 5% Tax, and Total calculation
- Formatted receipt display
- Receipt saved to `data/orders.txt`

### Exception Handling
- Empty order checkout
- Invalid input (non-numeric values)
- File I/O errors
- Invalid menu item selection

---

## Project Structure

```
SmartCafe/
├── include/
│   ├── Person.h
│   ├── MenuItem.h
│   ├── Order.h
│   ├── Customer.h
│   ├── Staff.h
│   └── FileHandler.h
├── src/
│   ├── Person.cpp
│   ├── MenuItem.cpp
│   ├── Order.cpp
│   ├── Customer.cpp
│   ├── Staff.cpp
│   ├── FileHandler.cpp
│   └── main.cpp
├── data/
│   ├── menu.txt
│   └── orders.txt
├── build/
├── dist/
└── README.md
```

---

## Compilation & Running

```bash
g++ -std=c++17 -Wall -O2 -o SmartCafe src/*.cpp
./SmartCafe
```

---

## OOP Concepts Used

| Concept | Where Used |
|---|---|
| Inheritance | Person → Customer, Staff |
| Encapsulation | Private members in all classes |
| Polymorphism | Virtual `displayInfo()` |
| Composition | Order contains vector of MenuItems |
| Exception Handling | All critical operations |
| File Handling | Menu persistence, receipt saving |
| STL Vectors | Menu list, order items, history |

---

## Default Login (Staff Portal)
| Username | Password | Role |
|---|---|---|
| admin | admin123 | Admin |
| ali | ali456 | Staff |

---

## Viva Prep – Quick Answers

**Composition vs Inheritance?**
Inheritance = "is-a" (Customer is a Person). Composition = "has-a" (Order has MenuItems).

**Why vector over array?**
Dynamic size, built-in methods (push_back, erase, size), no fixed limit.

**How does file handling work in C++?**
`ifstream` to read, `ofstream` to write. Open → read/write → close.

**What is modularity?**
Breaking code into separate files/classes so each part is independent and reusable.

**Exception handling benefits?**
Prevents crashes, handles errors gracefully, gives user-friendly messages.

---

Made with ❤️ for Software Engineering Lab – 5th Semester

## Git Branches
- `main` — stable production code
- `feature/menu-management` — Staff, FileHandler, menu data
- `feature/order-system` — Order, Customer, main program
