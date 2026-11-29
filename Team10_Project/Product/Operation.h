#pragma once
#include <string>
using namespace std;

struct OpNode {
    string operationLine = ""; //time + operation + status in one line
    OpNode* next = nullptr;
};

class OperationQueue {
private:
    OpNode* front;
    OpNode* rear;

public:
    OperationQueue();
    ~OperationQueue();

    bool isEmpty();
    void enqueue(string line);
    void dequeue();
    string Rear() const;
    string Front() const;
    void printAll();
};
