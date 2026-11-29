#pragma once
#include <iostream>
#include "Product.h"
using namespace std;

class Cart {
private:
	Product* product;
	int quantity;
public:
	Cart* next;
	Cart(Product* prod, int q);
	Product* get_product();
	int get_quantity();
};

class CustomerCart {
private:
	Cart* top;
public:
	CustomerCart();
	~CustomerCart();
	void Push(Product* prod, int q);
	void Pop();
	Cart* Top();
	bool isEmpty();
};
