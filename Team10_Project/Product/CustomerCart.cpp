#include <iostream>
#include "CustomerCart.h"

Cart::Cart(Product* prod, int q) : product(prod), quantity(q), next(nullptr) {};

Product* Cart::get_product() { return product; }

int Cart::get_quantity() { return quantity; }

CustomerCart::CustomerCart() { top = nullptr; }

void CustomerCart::Push(Product* prod, int q) {
	Cart* item = new Cart(prod, q);
	item->next = top;
	top = item;
}

void CustomerCart::Pop() {
	if (isEmpty()) { return; }
	Cart* temp = top;
	top = top->next;
	delete temp;
}

Cart* CustomerCart::Top() {
	return top;
}

bool CustomerCart::isEmpty() {
	return (top == nullptr);
}

CustomerCart::~CustomerCart() {
	while (!this->isEmpty()) {
		Pop();
	}
}

