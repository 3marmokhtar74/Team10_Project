#include <iostream>
#include "Product.h"

Product::Product(int id, string name, string category, int price, int stock) : productID(id), name(name), category(category), price(price),
    stock(stock), next(nullptr) {};

int Product::get_ID() {
    return productID;
}

string Product::get_name() {
    return name;
}

string Product::get_category() {
    return category;
}

int Product::get_price() {
    return price;
}

int Product::get_stock() {
    return stock;
}

void Product::set_ID(int id) {
    this->productID = id;
}

void Product::set_name(string name) {
    this->name = name;
}

void Product::set_category(string category) {
    this->category = category;
}

void Product::set_price(int price) {
    this->price = price;
}

void Product::set_stock(int stock) {
    this->stock = stock;
}

ProductList::ProductList() {
    head = nullptr;
}

ProductList::~ProductList() {
    while (head) {
        Product* temp = head;
        head = head->next;
        delete temp;
    }
}

bool ProductList::Add(int id, string name, string category, int price, int stock) { //Insert at Beginning
    Product* curr = head;
    if (price <= 0 || stock < 0) { return false; }
    while (curr) {
        if (curr->get_ID() == id) { return false; }
    }
    Product* newProduct = new Product(id, name, category, price, stock);
    newProduct->next = head;
    head = newProduct;
    return true;
}

bool ProductList::Remove(int removedProductID) {
    if (head == nullptr) { return false; }
    if (head->get_ID() == removedProductID){
        Product* temp = head;
        head = head->next;
        delete temp;
        return true;
    }
    if (head->next == nullptr) { return false; }
    Product* curr = head -> next;
    Product* prev = head;
    while (curr) {
        if (curr->get_ID() == removedProductID) {
            Product* temp = curr;
            prev->next = curr->next;
            delete temp;
            return true;
        }
    }
    return false;
}

Product* ProductList::Search(int searchedProductID) {
    Product* curr = head;
    while (curr) {
        if (curr->get_ID() == searchedProductID) {
            return curr;
        }
        curr = curr->next;
    }
}

bool ProductList::Find(int findProductID) {
    Product* curr = head;
    while (curr) {
        if (curr->get_ID() == findProductID) {
            return true;
        }
        curr = curr->next;
    }
    return false;
}

bool ProductList::Get(string getProductName) {
    Product* curr = head;
    while (curr) {
        if (curr->get_name() == getProductName) {
            return true;
        }
        curr = curr->next;
    }
    return false;
}




