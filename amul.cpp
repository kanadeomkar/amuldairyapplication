#include <iostream>
#include <iomanip>
#include <fstream>
using namespace std;

class Product {
public:
    int id;
    string name;
    float price;

    void setData(int i, string n, float p) {
        id = i;
        name = n;
        price = p;
    }

    void displayProduct() {
        cout << left << setw(10) << id 
             << setw(20) << name 
             << "Rs. " << fixed << setprecision(2) << price << endl;
    }
};

class DairyProduct : public Product {
public:
    DairyProduct() {}
    DairyProduct(int i, string n, float p) {
        setData(i, n, p);
    }
};

int main() {
    DairyProduct products[] = {
        DairyProduct(1, "Milk 1L", 45.0),
        DairyProduct(2, "Curd 500g", 30.0),
        DairyProduct(3, "Paneer 200g", 80.0),
        DairyProduct(4, "Butter 100g", 50.0),
        DairyProduct(5, "Cheese 200g", 120.0)
    };

    int numProducts = 5;
    string customerName, phone;
    cout << "\n==============================\n";
    cout << "   DAIRY SHOP BILLING SYSTEM  \n";
    cout << "==============================\n";

    cout << "\nEnter Customer Name: ";
    getline(cin, customerName);
    cout<<customerName;

    cout << "Enter Phone Number: ";
    getline(cin, phone);

    cout << "\nAvailable Products:\n";
    cout << left << setw(10) << "ID" << setw(20) << "Product" << "Price\n";
    cout << "-------------------------------------------\n";

    for (int i = 0; i < numProducts; i++) {
        products[i].displayProduct();
    }

    int id, qty;
    char more;
    float total = 0;

    string fileName = "Bill_" + customerName + ".txt";
    for (char &c : fileName) {
        if (c == ' ') c = '_';
    }

    ofstream customerBill(fileName);
    ofstream mainBill("Bill.txt", ios::app);

    customerBill << "\n==============================\n";
    customerBill << "         CUSTOMER BILL        \n";
    customerBill << "==============================\n";
    customerBill << "Name: " << customerName << "\n";
    customerBill << "Phone: " << phone << "\n";
    customerBill << "-------------------------------------------\n";
    customerBill << left << setw(20) << "Product"
                 << setw(10) << "Qty"
                 << setw(10) << "Price"
                 << setw(10) << "Total" << endl;
    customerBill << "-------------------------------------------\n";

    mainBill << "\n==============================\n";
    mainBill << "Name: " << customerName << "\n";
    mainBill << "Phone: " << phone << "\n";
    mainBill << "-------------------------------------------\n";

    cout << "\nEnter items to purchase:\n";
    do {
        cout << "\nEnter Product ID: ";
        cin >> id;
        cout << "Enter Quantity: ";
        cin >> qty;

        if (id > 0 && id <= numProducts) {
            float itemTotal = qty * products[id - 1].price;
            total += itemTotal;

            cout << "Added: " << products[id - 1].name 
                 << " x " << qty << " = Rs. " << itemTotal << endl;

            customerBill << left << setw(20) << products[id - 1].name
                         << setw(10) << qty
                         << setw(10) << products[id - 1].price
                         << setw(10) << itemTotal << endl;

            mainBill << left << setw(20) << products[id - 1].name
                     << setw(10) << qty
                     << setw(10) << products[id - 1].price
                     << setw(10) << itemTotal << endl;
        } else {
            cout << "Invalid Product ID! Try again.\n";
        }

        cout << "Add more items? (y/n): ";
        cin >> more;
    } while (more == 'y' || more == 'Y');

    cout << "\n-------------------------------------------\n";
    cout << "TOTAL BILL: Rs. " << total << endl;
    cout << "-------------------------------------------\n";

    customerBill << "-------------------------------------------\n";
    customerBill << "Grand Total: Rs. " << total << endl;
    customerBill << "-------------------------------------------\n";
    customerBill << "Thank you for shopping!\n";

    mainBill << "Grand Total: Rs. " << total << endl;
    mainBill << "-------------------------------------------\n";

    customerBill.close();
    mainBill.close();

    cout << "\nBill saved successfully as " << fileName << " ✅\n";
    cout << "Also appended to Bill.txt ✅\n";
    cout << "Thank you for shopping, " << customerName << "!\n";

    return 0;
}