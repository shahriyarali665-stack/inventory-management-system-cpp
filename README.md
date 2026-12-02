# Inventory Management System - C++

## 📋 About This Project
This is a console-based Inventory Management System developed in C++ for **Devixo Solutions Internship - Week 3 Task 03**.

This system is used to manage products in a shop, track stock, sell products, and generate reports.

## ✨ Features of This Project
- Add New Product (ID, Name, Quantity, Price)
- Update Existing Product
- Delete Product
- Search Product by ID
- Show All Products with Total Value
- Sell Product - Stock Auto Decreases + Sales Receipt
- Low Stock Alert - When Quantity < 5
- Generate Report - Total Products, Total Stock, Total Value
- File Handling - Data Saved in `inventory.txt`

## 🛠️ Concepts Used in This Project
- Class & Object - `Product`, `Inventory`
- Inheritance - `PerishableProduct : public Product`
- Polymorphism - `virtual display()` Overridden
- Encapsulation - Protected Data Members
- STL Vector - `vector<Product*>`
- File Handling - `ifstream` / `ofstream`

## 📁 Files in This Project
- `inventory.cpp` - Main Code
- `inventory.txt` - Saved Data
- `README.md` - This File

## ▶️ How to Run This Project
```bash
g++ inventory.cpp -o inventory
./inventory
