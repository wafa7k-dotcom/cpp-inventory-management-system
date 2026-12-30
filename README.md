# Inventory Management System (C++)

A menu-driven console program that tracks stock in a store. Items are kept in an
STL `std::map` keyed by item ID, so lookup, insertion and deletion are O(log n) and the
report is always sorted by ID.

## Features

| Menu option | What it does |
|---|---|
| Add New Item | Stores name, category, quantity and price; rejects duplicate IDs |
| Update Stock Levels | Adds or removes stock; refuses to remove more than is available |
| Search for an Item | Finds an item by ID or by exact name |
| View Low Stock Items | Lists items with 5 units or fewer |
| Generate Inventory Report | Prints a table of all items and the total stock value |

## Build and run

Needs a C++17 compiler.

```bash
g++ -std=c++17 -Wall -Wextra -o inventory main.cpp
./inventory
```

Run the example session:

```bash
./inventory < examples/demo_input.txt
```

It ends with this report:

```text
        ID                Name       Category  Quantity    Price
-----------------------------------------------------------------
         1           HP laptop         device        10   3000.00
         2          Apple ipad         device        25   4500.00
         3       Huawei laptop         device         8   4000.00

Total Inventory Value: $174500.00
```

## Limitations

- Data is held in memory only and is lost when the program exits.
- Quantities and prices are not checked for negative or non-numeric values.

## About

University team project for a data structures course.

| Team member | Part |
|---|---|
| Roaa Alhammad | `addItem()` |
| Layla Aldahami | `updateStock()` |
| Lamis Aldukhayyil | `searchItem()` |
| Wafaa Alluhidan | `viewLowStock()` |
| Wareef Alsuwayeh | `generateReport()` |

The source file was restored from the code shown in the project presentation. The
`Item` struct, the class declaration and the end-of-input check in the menu were
rewritten, because the slides did not include the declarations.
