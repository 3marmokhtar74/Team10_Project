#include "Operation.h"
#include <iostream>
using namespace std;

OperationQueue::OperationQueue() {
    front = nullptr;
    rear = nullptr;
}

OperationQueue::~OperationQueue() {
    while (!isEmpty()) {
        dequeue();
    }
}

bool OperationQueue::isEmpty() {
    return front == nullptr;
}

void OperationQueue::enqueue(string line) {
    OpNode* newNode = new OpNode;
    newNode->operationLine = line;
    newNode->next = nullptr;

    if (isEmpty()) {
        front = newNode;
        rear = newNode;
    }
    else {
        rear->next = newNode;
        rear = newNode;
    }
}

void OperationQueue::dequeue() {
    if (isEmpty()) return;

    OpNode* temp = front;
    front = front->next;

    if (front == nullptr) {
        rear = nullptr;
    }

    delete temp;
}

string OperationQueue::Rear() const {
    return rear->operationLine;
}

string OperationQueue::Front() const {
    return front->operationLine;
}

void OperationQueue::printAll() {
    OpNode* curr = front;
    while (curr != nullptr) {
        cout << curr->operationLine << endl;
        curr = curr->next;
    }
}