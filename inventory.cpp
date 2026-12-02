#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

// ============ BASE CLASS ============
class Product {
protected:
    int id;
    string name;
    int quantity;
    double price;

public:
    Product() {}
    Product(int i, string n, int q, double p) {
        id = i; name = n; quantity = q; price = p;
    }

    int getId() { return id; }
    string getName() { return name; }
    int getQuantity() { return quantity; }
    double getPrice() { return price; }

    void setQuantity(int q) { quantity = q; }
    void setPrice(double p) { price = p; }
    void setName(string n) { name = n; }

    virtual void display() {
        cout << left << setw(8) << id
             << setw(20) << name
             << setw(12) << quantity
             << setw(12) << price
             << setw(15) << quantity * price << endl;
    }
};

// ============ DERIVED CLASS : Inheritance ============
class PerishableProduct : public Product {
    string expiryDate;
public:
    PerishableProduct(int i, string n, int q, double p, string e)
        : Product(i, n, q, p) { expiryDate = e; }

    void display() override {
        Product::display();
        cout << "   -> Perishable | Expiry: " << expiryDate << endl;
    }
};

// ============ INVENTORY MANAGER ============
class Inventory {
    vector<Product*> products;
    string filename = "inventory.txt";

public:
    void loadFromFile() {
        ifstream file(filename);
        if (!file) return;
        int id, qty; string name; double price;
        while (file >> id >> name >> qty >> price) {
            products.push_back(new Product(id, name, qty, price));
        }
        file.close();
    }

    void saveToFile() {
        ofstream file(filename);
        for (auto p : products) {
            file << p->getId() << " " << p->getName() << " "
                 << p->getQuantity() << " " << p->getPrice() << endl;
        }
        file.close();
    }

    void addProduct() {
        int id, qty; string name; double price;
        cout << "\nEnter ID: "; cin >> id;
        cout << "Enter Name (no space): "; cin >> name;
        cout << "Enter Quantity: "; cin >> qty;
        cout << "Enter Price: "; cin >> price;
        products.push_back(new Product(id, name, qty, price));
        saveToFile();
        cout << "Product Added Successfully!\n";
    }

    void updateProduct() {
        int id; cout << "\nEnter ID to Update: "; cin >> id;
        for (auto p : products) {
            if (p->getId() == id) {
                int qty; double price; string name;
                cout << "New Name: "; cin >> name;
                cout << "New Quantity: "; cin >> qty;
                cout << "New Price: "; cin >> price;
                p->setName(name); p->setQuantity(qty); p->setPrice(price);
                saveToFile();
                cout << "Product Updated!\n";
                return;
            }
        }
        cout << "Product Not Found!\n";
    }

    void deleteProduct() {
        int id; cout << "\nEnter ID to Delete: "; cin >> id;
        for (int i = 0; i < products.size(); i++) {
            if (products[i]->getId() == id) {
                delete products[i];
                products.erase(products.begin() + i);
                saveToFile();
                cout << "Product Deleted!\n";
                return;
            }
        }
        cout << "Product Not Found!\n";
    }

    void searchProduct() {
        int id; cout << "\nEnter ID to Search: "; cin >> id;
        for (auto p : products) {
            if (p->getId() == id) {
                cout << "\n--- Found ---\n";
                p->display();
                return;
            }
        }
        cout << "Product Not Found!\n";
    }

    void showAll() {
        if (products.empty()) { cout << "\nInventory Empty!\n"; return; }
        cout << "\n" << left << setw(8) << "ID" << setw(20) << "Name"
             << setw(12) << "Qty" << setw(12) << "Price" << setw(15) << "Total" << endl;
        cout << "----------------------------------------------------------\n";
        for (auto p : products) p->display();
        checkLowStock();
    }

    void checkLowStock() {
        cout << "\n--- Low Stock Alert (Qty < 5) ---\n";
        bool found = false;
        for (auto p : products) {
            if (p->getQuantity() < 5) {
                cout << "LOW STOCK: " << p->getName() << " - Only " << p->getQuantity() << " left!\n";
                found = true;
            }
        }
        if (!found) cout << "All products have good stock.\n";
    }

    void generateReport() {
        double totalValue = 0; int totalStock = 0;
        for (auto p : products) {
            totalValue += p->getQuantity() * p->getPrice();
            totalStock += p->getQuantity();
        }
        cout << "\n========== INVENTORY REPORT ==========\n";
        cout << "Total Products: " << products.size() << endl;
        cout << "Available Stock: " << totalStock << endl;
        cout << "Total Inventory Value: Rs. " << totalValue << endl;
        cout << "=======================================\n";
    }

    void sellProduct() {
        int id, qty; cout << "\nEnter Product ID to Sell: "; cin >> id;
        cout << "Enter Quantity: "; cin >> qty;
        for (auto p : products) {
            if (p->getId() == id) {
                if (p->getQuantity() < qty) {
                    cout << "Not Enough Stock!\n"; return;
                }
                p->setQuantity(p->getQuantity() - qty);
                double bill = qty * p->getPrice();
                saveToFile();
                cout << "\n========== SALES RECEIPT ==========\n";
                cout << "Product: " << p->getName() << endl;
                cout << "Quantity: " << qty << endl;
                cout << "Price per item: Rs. " << p->getPrice() << endl;
                cout << "Total Bill: Rs. " << bill << endl;
                cout << "Remaining Stock: " << p->getQuantity() << endl;
                cout << "==================================\n";
                return;
            }
        }
        cout << "Product Not Found!\n";
    }
};

// ============ MAIN MENU ============
int main() {
    Inventory inv;
    inv.loadFromFile();
    int choice;

    do {
        cout << "\n====== DEVIXO INVENTORY SYSTEM ======\n";
        cout << "1. Add Product\n";
        cout << "2. Update Product\n";
        cout << "3. Delete Product\n";
        cout << "4. Search Product\n";
        cout << "5. Show All Products\n";
        cout << "6. Generate Report\n";
        cout << "7. Sell Product (Receipt)\n";
        cout << "0. Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: inv.addProduct(); break;
            case 2: inv.updateProduct(); break;
            case 3: inv.deleteProduct(); break;
            case 4: inv.searchProduct(); break;
            case 5: inv.showAll(); break;
            case 6: inv.generateReport(); break;
            case 7: inv.sellProduct(); break;
            case 0: cout << "Thanks for using Devixo System!\n"; break;
            default: cout << "Invalid Choice!\n";
        }
    } while (choice != 0);
    return 0;
}
