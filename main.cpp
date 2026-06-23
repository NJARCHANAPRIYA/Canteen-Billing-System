#include <iostream>
#include <string>
#include <map>
#include <algorithm>
#include <cctype>
using namespace std;

// Function to convert a string to lowercase
string toLowerCase(const string& str) {
    string lowerStr = str;
    transform(lowerStr.begin(), lowerStr.end(), lowerStr.begin(), ::tolower);
    return lowerStr;
}

class CanteenBillingSystem {
private:
    map<string, double> menu;
    map<string, int> orders;

public:
    CanteenBillingSystem() {
        // Initialize menu with items and prices
        menu["veg burger"] = 50.0;
        menu["cheese pizza"] = 120.0;
        menu["spaghetti"] = 70.0;
        menu["grilled sandwich"] = 40.0;
        menu["iced tea"] = 35.0;
        menu["lemonade"] = 55.0;
    }

    void displayMenu() {
        cout << "\n----- Canteen Menu -----\n";
        for (auto& item : menu) {
            cout << item.first << " - Rs " << item.second << endl;
        }
        cout << "------------------------\n";
    }

    void takeOrder() {
        string item;
        int quantity;
        char another = 'y';

        while (another == 'y' || another == 'Y') {
            displayMenu();

            cout << "Enter the item name: ";
            getline(cin, item);

            string lowerItem = toLowerCase(item);
            bool found = false;

            for (auto& menuItem : menu) {
                if (toLowerCase(menuItem.first) == lowerItem) {
                    found = true;

                    cout << "Enter the quantity: ";
                    cin >> quantity;
                    cin.ignore();

                    if (quantity > 0) {
                        orders[menuItem.first] += quantity;
                    } else {
                        cout << "Please enter a valid quantity greater than 0.\n";
                    }
                    break;
                }
            }

            if (!found) {
                cout << "Item not found in the menu.\n";
            }

            cout << "Would you like to order another item? (y/n): ";
            cin >> another;
            cin.ignore();
        }
    }

    void generateReceipt() {
        cout << "\n----- Receipt -----\n";

        if (orders.empty()) {
            cout << "No items ordered.\n";
            return;
        }

        double total = 0.0;

        for (auto& order : orders) {
            cout << order.first
                 << " (x" << order.second << ") - Rs "
                 << menu[order.first] * order.second << endl;

            total += menu[order.first] * order.second;
        }

        cout << "--------------------\n";
        cout << "Total Bill: Rs " << total << endl;
    }
};

int main() {
    CanteenBillingSystem canteen;

    cout << "Welcome to the Canteen Billing System!\n";

    canteen.takeOrder();
    canteen.generateReceipt();

    return 0;
}