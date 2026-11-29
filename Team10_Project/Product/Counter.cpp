#include <iostream>
#include "Counter.h"
#include "Customer.h"
using namespace std;

R_Counter::R_Counter(Customer* c) {
    customer = c;
    next = nullptr;
}

Customer* R_Counter::get_customer() {
    return customer;
}

RegularCounterQueue::RegularCounterQueue() { list = nullptr; }

RegularCounterQueue::~RegularCounterQueue() {
    while (!isEmpty()) {
        dequeue();
    }
}

bool RegularCounterQueue::isEmpty() const {
    return list == nullptr;
}

void RegularCounterQueue::enqueue(Customer* c) {
    R_Counter* customerInCounter = new R_Counter(c);
    customerInCounter->next = list;
    list = customerInCounter;
}

void RegularCounterQueue::dequeue() {
    if (isEmpty()) { return; }
    if (list->next == nullptr) {
        R_Counter* C = list;
        list = nullptr;
        delete C;
    }
    R_Counter* curr = list;
    while (curr->next->next) {
        curr = curr->next;
    }
    R_Counter* C = curr->next;
    curr->next = nullptr;
    delete C;

}

Customer* RegularCounterQueue::front() const {
    R_Counter* curr = list;
    while (curr->next) {
        curr = curr->next;
    }
    return curr->get_customer();
}

Customer* RegularCounterQueue::rear() const {
    return list->get_customer();
}

PriorityNode::PriorityNode(Customer* c, int prio) {
    this->customer = c;
    this->priority = prio;
    this->next = nullptr;
}

Customer* PriorityNode::get_customer() {
    return customer;
}

int PriorityNode::get_priority() {
    return priority;
}

PriorityQueue::PriorityQueue() {
    this->head = nullptr;
}

PriorityQueue::~PriorityQueue() {
    PriorityNode* curr = head;
    while (curr != nullptr) {
        PriorityNode* nextNode = curr->next;
        delete curr;
        curr = nextNode;
    }
    head = nullptr;
}

bool PriorityQueue::isEmpty() const {
    return head == nullptr;
}

void PriorityQueue::enqueue(Customer* c, int priority) {
    PriorityNode* newNode = new PriorityNode(c, priority);
    if (head == nullptr || priority < head->get_priority()) {
        newNode->next = head;
        head = newNode;
    }
    else {
        PriorityNode* curr = head;
        while (curr->next != nullptr && curr->next->get_priority() <= priority) {
            curr = curr->next;
        }
        newNode->next = curr->next;
        curr->next = newNode;
    }
}

void PriorityQueue::dequeue() {
    if (isEmpty()) {
        return;
    }
    PriorityNode* victim = head;
    head = head->next;
    delete victim;
}

Customer* PriorityQueue::peek() const {
    return head->get_customer();
}

int PriorityQueue::peekPriority() const {
    if (isEmpty()) {
        return -1;
    }
    return head->get_priority();
}




