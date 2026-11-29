#pragma once
#include "Product.h"

class itemsToSort {
private:
	Product* product;
public:
	itemsToSort(Product* prod);
};

class SortedProducts {
private:
	int size;
	itemsToSort** prod;
public:
	SortedProducts* next;
	SortedProducts(int size);
	~SortedProducts();
	itemsToSort** get_sortedItems();
	void sortID(char order);
	void sortPrice(char order);
};

class SortReport {
private:
	SortedProducts* front;
	SortedProducts* rear;
public:
	SortReport();
	~SortReport();
	void Enqueue(SortedProducts* item);
	void Dequeue();
	bool IsEmpty();
	SortedProducts* Front();
	SortedProducts* Rear();
};


