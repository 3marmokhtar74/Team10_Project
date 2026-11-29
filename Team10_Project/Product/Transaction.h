#pragma once
#include "Customer.h"

class TransactionStack {
private:
    Transaction* top;
public:
    int count;
    //static TransactionStack& getInstance();
    TransactionStack();
    ~TransactionStack();
    void push(int transactionNo, Customer* customer);
    void pop();
    bool isEmpty() const;
    Transaction* peek() const;
};

class Transaction {
private:
    int TransactionNo;
    Customer* customer;
public:
    Transaction* next;
    Transaction(int transactionNo, Customer* c);
    int getTransactionNo() const;
    int getCustomerID() const;
    int getCounterID() const;
    int getFinishTime() const;

    CustomerCart* getCart() const;
    double getBill() const;
};
