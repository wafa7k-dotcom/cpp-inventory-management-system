#include <iomanip>
#include <iostream>
#include <map>
#include <string>

using namespace std;

// Details stored for each inventory item (the item ID is the map key)
struct Item {
    string name;
    string category;
    int quantity;
    double price;
};

class InventoryManagementSystem {
private:
    map<string, Item> inventory;    // Ordered map: item ID -> item details
    const int lowStockThreshold = 5;

public:
    void addItem() {
        string id, name, category;
        int quantity;
        double price;

        cout << "\nEnter Item ID: "; // Ask the user to enter the item ID
        cin >> id;
        if (inventory.find(id) != inventory.end()) { // The ID must be unique
            cout << "Item with this ID already exists!\n";
            return;
        }
        // The ID is new, so ask for the rest of the item's data
        cout << "Enter Item Name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Enter Item Category: ";
        getline(cin, category);
        cout << "Enter Quantity: ";
        cin >> quantity;
        cout << "Enter Price: ";
        cin >> price;
        // The ID is the key and {name, category, quantity, price} is the value
        inventory[id] = {name, category, quantity, price};
        cout << "Item added successfully!\n";
    }

    void updateStock() {
        string id;
        int quantityChange;
        char operation;

        cout << "\nEnter Item ID: "; // Ask for the item ID
        cin >> id;

        if (inventory.find(id) == inventory.end()) { // Check if the item exists
            cout << "Item not found!\n";
            return;
        }
        // Ask the user if they want to add or reduce stock
        cout << "Enter '+' to add stock or '-' to reduce stock: ";
        cin >> operation;
        cout << "Enter Quantity to Update: "; // Ask how much stock to add or reduce
        cin >> quantityChange;

        if (operation == '+') {
            inventory[id].quantity += quantityChange;
            cout << "Stock updated. New Quantity: " << inventory[id].quantity << endl;
        } else if (operation == '-') {
            // Before reducing, check if there is enough stock
            if (inventory[id].quantity >= quantityChange) {
                inventory[id].quantity -= quantityChange;
                cout << "Stock updated. New Quantity: " << inventory[id].quantity << endl;
            } else {
                cout << "Not enough stock to remove!\n";
            }
        } else {
            cout << "Invalid operation!\n";
        }
    }

    void searchItem() {
        string query;
        cout << "\nEnter Item ID or Name to Search: ";
        cin.ignore();
        getline(cin, query);

        for (const auto& [id, item] : inventory) {
            if (id == query || item.name == query) { // Match on the ID or the name
                cout << "\nItem Found:\n"
                     << "ID: " << id << "\n"
                     << "Name: " << item.name << "\n"
                     << "Category: " << item.category << "\n"
                     << "Quantity: " << item.quantity << "\n"
                     << "Price: $" << fixed << setprecision(2) << item.price << "\n";
                return; // Stop at the first match
            }
        }
        cout << "Item not found!\n";
    }

    void viewLowStock() {
        // Display items with low stock
        cout << "\nLow Stock Items (Threshold: " << lowStockThreshold << "):\n";
        bool LowStock = false; // Flag to check if any low stock items exist
        // Loop through inventory items
        for (const auto& [id, item] : inventory) {
            // Check if item quantity is below or equal to the threshold
            if (item.quantity <= lowStockThreshold) {
                LowStock = true; // Mark low stock found
                cout << "ID: " << id << ", Name: " << item.name
                     << ", Quantity: " << item.quantity << "\n";
            }
        }
        // If no items were found with low stock, print a message
        if (!LowStock) {
            cout << "No items with low stock.\n";
        }
    }

    void generateReport() {
        double total = 0.0; // Total value of inventory stock
        cout << "\nInventory Report:\n"
             << setw(10) << "ID" << setw(20) << "Name" << setw(15) << "Category"
             << setw(10) << "Quantity" << setw(10) << "Price\n";
        cout << string(65, '-') << endl;
        for (const auto& [id, item] : inventory) {
            total += item.quantity * item.price; // Update the total value
            cout << setw(10) << id << setw(20) << item.name << setw(15) << item.category
                 << setw(10) << item.quantity << setw(10) << fixed << setprecision(2) << item.price << "\n";
        }
        cout << "\nTotal Inventory Value: $" << fixed << setprecision(2) << total << "\n";
    }
};

int main() {
    InventoryManagementSystem Item;
    int choice;

    do {
        cout << "\n-- Inventory Management System (IMS) --\n"
             << "1. Add New Item\n"
             << "2. Update Stock Levels\n"
             << "3. Search for an Item\n"
             << "4. View Low Stock Items\n"
             << "5. Generate Inventory Report\n"
             << "6. Exit\n"
             << "Enter your choice: ";
        if (!(cin >> choice)) { // Stop on non-numeric input or end of input
            cout << "\nInvalid input. Exiting.\n";
            return 1;
        }

        switch (choice) {
            case 1:
                Item.addItem();
                break;
            case 2:
                Item.updateStock();
                break;
            case 3:
                Item.searchItem();
                break;
            case 4:
                Item.viewLowStock();
                break;
            case 5:
                Item.generateReport();
                break;
            case 6:
                cout << "Exiting the system. Bye!\n";
                break;
            default:
                cout << "Invalid choice! Please try again.\n";
        }
    } while (choice != 6);

    return 0;
}
