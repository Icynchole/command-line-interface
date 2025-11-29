#include <iostream>
#include <vector>
#include <iomanip>
#include <limits> // For input validation

using namespace std;

struct MenuItem {
    string name;
    string size;
    double price;
};

void displayMenu(const vector<MenuItem>& menu) {
    cout << "\n          Potato Mojos Menu          \n";
    cout << "-----------------------------------------\n";
    cout << setw(5) << left << "#" << setw(30) << left << "Item" << setw(10) << "Size" << setw(10) << "Price" << endl;
    cout << "-----------------------------------------\n";
    for (size_t i = 0; i < menu.size(); ++i) {
        cout << setw(5) << left << i + 1 << setw(30) << left << menu[i].name 
             << setw(10) << menu[i].size 
             << "₱" << fixed << setprecision(2) << menu[i].price << endl;
    }
    cout << "-----------------------------------------\n";
}

void takeOrder(const vector<MenuItem>& menu, vector<pair<MenuItem, int>>& order) {
    int choice, quantity;
    do {
        cout << "\nEnter the item number you want to order (or 0 to finish): ";
        cin >> choice;

        // Input validation
        if(cin.fail()) {
            cin.clear(); // clear error
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // discard input
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        if (choice > 0 && choice <= static_cast<int>(menu.size())) {
            cout << "Enter the quantity: ";
            cin >> quantity;
            if(cin.fail() || quantity <= 0) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid quantity. Please enter a positive number.\n";
                continue;
            }
            order.push_back({menu[choice - 1], quantity});
            cout << "Added " << quantity << " " << menu[choice - 1].name 
                 << " (" << menu[choice - 1].size << ") to your order.\n";
        } else if (choice != 0) {
            cout << "Invalid item number. Please try again.\n";
        }
    } while (choice != 0);
}

double calculateTotal(const vector<pair<MenuItem, int>>& order) {
    double total = 0.0;
    for (const auto& item : order) {
        total += item.first.price * item.second;
    }
    return total;
}

void displayOrder(const vector<pair<MenuItem, int>>& order) {
    cout << "\n          Your Order          \n";
    cout << "-----------------------------------------\n";
    cout << setw(30) << left << "Item" << setw(10) << "Size" 
         << setw(10) << "Quantity" << setw(10) << "Price" << endl;
    cout << "-----------------------------------------\n";
    for (const auto& item : order) {
        cout << setw(30) << left << item.first.name << setw(10) << item.first.size 
             << setw(10) << item.second << "₱" << fixed << setprecision(2) 
             << item.first.price * item.second << endl;
    }
    cout << "-----------------------------------------\n";
    cout << "Total: ₱" << fixed << setprecision(2) << calculateTotal(order) << endl;
}

int main() {
    vector<MenuItem> menu = {
        {"Plain Potato Mojos", "Small", 49.00},
        {"Plain Potato Mojos", "Large", 69.00},
        {"Flavored Potato Mojos (Cheese & Sour Cream)", "Small", 69.00},
        {"Flavored Potato Mojos (Cheese & Sour Cream)", "Large", 89.00},
        {"Crispy Potato Mojos", "Small", 59.00},
        {"Crispy Potato Mojos", "Large", 79.00}
    };

    char anotherOrder;
    do {
        vector<pair<MenuItem, int>> order; // Reset order every new placement
        displayMenu(menu);
        takeOrder(menu, order);
        if (!order.empty()) {
            displayOrder(order);
        } else {
            cout << "\nNo items were ordered.\n";
        }
        cout << "\nDo you want to place another order? (y/n): ";
        cin >> anotherOrder;
    } while (anotherOrder == 'y' || anotherOrder == 'Y');

    cout << "\nThank you for your order! Please come again!\n";
    return 0;
}