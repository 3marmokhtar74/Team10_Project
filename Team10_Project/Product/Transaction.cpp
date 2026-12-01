#include <iostream>
#include "Transaction.h"
#include "Customer.h"

Transaction::Transaction(int transactionNo, Customer* c)
    : TransactionNo(transactionNo), customer(c) {
    next = nullptr;
}

int Transaction::getTransactionNo() const {
    return TransactionNo;
}

int Transaction::getCustomerID() const {
    return customer->get_id();
}

int Transaction::getCounterID() const {
    return customer->get_counter_number();
}

int Transaction::getFinishTime() const {
    return customer->get_finish_time();
}

CustomerCart* Transaction::getCart() const {
    return customer->get_cart();
}

double Transaction::getBill() const {
    return customer->get_bill_total();
}

TransactionStack::TransactionStack() {
    top = nullptr;
    count = 0;
}

TransactionStack::~TransactionStack() {
    while (!isEmpty()) {
        pop();
        count--;
    }
}

void TransactionStack::push(int transactionNo, Customer* customer) {
    Transaction* trn = new Transaction(transactionNo, customer);
    trn->next = top;
    top = trn;
    count++;
}

void TransactionStack::pop() {
    if (isEmpty()) { return; }
    Transaction* trn = top;
    top = top->next;
    delete trn;
    count--;
}

bool TransactionStack::isEmpty() const {
    return top == nullptr;
}

Transaction* TransactionStack::peek() const {
    return top;
}