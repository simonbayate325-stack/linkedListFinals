// Lastname_Firstname_ShoppingCart.cpp
// Shopping Cart System using Linked List
// Author: Your Name

#include <iostream>
#include <string>
#include <limits>
#include <iomanip>

using namespace std;

struct Item {
    int id;
    string name;
    double price;
    int quantity;
    Item* next;
    Item(int _id, string _name, double _price, int _quantity)
        : id(_id), name(_name), price(_price), quantity(_quantity), next(nullptr) {}
};

class ShoppingCart {
private:
    Item* head;
    int nextId;

public:
    ShoppingCart() : head(nullptr), nextId(1) {}

    ~ShoppingCart() {
        clearCart();
    }

    void addItem(const string& name, double price, int quantity) {
        Item* newItem = new Item(nextId++, name, price, quantity);
        if (!head) {
            head = newItem;
        } else {
            Item* cur = head;
            while (cur->next) cur = cur->next;
            cur->next = newItem;
        }
        cout << fixed << setprecision(2);
        cout << "Added: [" << newItem->id << "] " << newItem->name << " - $" << newItem->price
             << " x " << newItem->quantity << "\n";
    }

    void removeItemById(int id) {
        if (!head) {
            cout << "Cart is empty.\n";
            return;
        }
        if (head->id == id) {
            Item* tmp = head;
            head = head->next;
            cout << "Removed: [" << tmp->id << "] " << tmp->name << "\n";
            delete tmp;
            return;
        }
        Item* cur = head;
        while (cur->next && cur->next->id != id) cur = cur->next;
        if (cur->next && cur->next->id == id) {
            Item* tmp = cur->next;
            cur->next = tmp->next;
            cout << "Removed: [" << tmp->id << "] " << tmp->name << "\n";
            delete tmp;
        } else {
            cout << "Item with ID " << id << " not found.\n";
        }
    }

    void displayCart() const {
        if (!head) {
            cout << "Cart is empty.\n";
            return;
        }
        cout << fixed << setprecision(2);
        cout << "======== Shopping Cart ========\n";
        double total = 0.0;
        Item* cur = head;
        while (cur) {
            double itemTotal = cur->price * cur->quantity;
            cout << "[" << cur->id << "] " << cur->name
                 << " - $" << cur->price << " x " << cur->quantity
                 << " = $" << itemTotal << "\n";
            total += itemTotal;
            cur = cur->next;
        }
        cout << "Total: $" << total << "\n";
        cout << "==============================\n";
    }

    void searchItem(const string& key) const {
        if (!head) {
            cout << "Cart is empty.\n";
            return;
        }
        bool found = false;
        Item* cur = head;
        while (cur) {
            if (cur->name.find(key) != string::npos) {
                cout << "Found: [" << cur->id << "] " << cur->name << " - $" << cur->price
                     << " x " << cur->quantity << "\n";
                found = true;
            }
            cur = cur->next;
        }
        if (!found) cout << "No items containing \"" << key << "\" found in the cart.\n";
    }

    void clearCart() {
        Item* cur = head;
        while (cur) {
            Item* tmp = cur->next;
            delete cur;
            cur = tmp;
        }
        head = nullptr;
        cout << "Cart cleared.\n";
    }
};

int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (value >= 0) return value;
            cout << "Enter a non-negative number.\n";
        } else {
            cout << "Invalid input. Try again.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

double readDouble(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (value >= 0) return value;
            cout << "Enter a non-negative price.\n";
        } else {
            cout << "Invalid input. Try again.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

int main() {
    ShoppingCart cart;
    int choice;

    while (true) {
        cout << "\n======== Shopping Cart Menu ========\n";
        cout << "1. Add Item\n";
        cout << "2. Remove Item by ID\n";
        cout << "3. Display Cart\n";
        cout << "4. Search Item\n";
        cout << "5. Clear Cart\n";
        cout << "6. Exit\n";
        choice = readInt("Choose: ");

        if (choice == 1) {
            string name;
            double price;
            int quantity;
            cout << "Enter item name: ";
            getline(cin, name);
            price = readDouble("Enter item price: $");
            quantity = readInt("Enter quantity: ");
            cart.addItem(name, price, quantity);
        } else if (choice == 2) {
            int id = readInt("Enter item ID to remove: ");
            cart.removeItemById(id);
        } else if (choice == 3) {
            cart.displayCart();
        } else if (choice == 4) {
            string key;
            cout << "Enter item name keyword to search: ";
            getline(cin, key);
            cart.searchItem(key);
        } else if (choice == 5) {
            cart.clearCart();
        } else if (choice == 6) {
            cout << "Exiting Shopping Cart...\n";
            break;
        } else {
            cout << "Invalid choice.\n";
        }
    }
    return 0;
} 