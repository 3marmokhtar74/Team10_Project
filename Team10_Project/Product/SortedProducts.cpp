#include <iostream>
#include "SortedProducts.h"
using namespace std;

itemsToSort::itemsToSort(Product* prod)
{
    product = prod;
}

SortedProducts::SortedProducts(int size)
{
    this->size = size;
    prod = new itemsToSort* [size];
    for (int i = 0; i < size; i++) { prod[i] = nullptr; }
    next = nullptr;
}

SortedProducts::~SortedProducts()
{
    delete[] prod;
}

itemsToSort** SortedProducts::get_sortedItems()
{
    return prod;
}

void SortedProducts::sortID(char order)
{
    // To Do (Either Quick Sort or Insertion Sort)
}

void SortedProducts::sortPrice(char order)
{
    // To Do (Either Quick Sort or Insertion Sort)
}

SortReport::SortReport()
{
    front = nullptr;
    rear = nullptr;
}

SortReport::~SortReport()
{
    while (!IsEmpty()) { 
        Dequeue(); 
    }
}

bool SortReport::IsEmpty()
{
    return front == nullptr;
}

void SortReport::Enqueue(SortedProducts* item)
{
    if (item == nullptr) { return; }
    item->next = nullptr;
    if (IsEmpty())
    {
        front = item;
        rear = item;
    }
    else
    {
        rear->next = item;
        rear = item;
    }
}

void SortReport::Dequeue()
{
    if (IsEmpty()) { return; }
    SortedProducts* temp = front;
    front = front->next;
    if (front == nullptr) { rear = nullptr; }
    delete temp;
}

SortedProducts* SortReport::Front()
{
    return front;
}

SortedProducts* SortReport::Rear()
{
    return rear;
}