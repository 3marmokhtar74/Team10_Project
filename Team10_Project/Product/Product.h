#pragma once
#include <iostream>
using namespace std;

class Product {
private:
	int productID;
	string name;
	string category;
	int price;
	int stock;
public:
	Product* next;
	Product(int id, string name, string category, int price, int stock);
	int get_ID();
	string get_name();
	string get_category();
	int get_price();
	int get_stock();
	void set_ID(int id);
	void set_name(string name);
	void set_category(string category);
	void set_price(int price);
	void set_stock(int stock);
};

class ProductList {
private:
	Product* head;
public:
	ProductList();
	bool Add(int id, string name, string category, int price, int stock);
	bool Remove(int removedProductID);
	Product* Search(int searchedProductID);
	bool Find(int findProductID);
	bool Get(string getProductName);
	~ProductList();
};
