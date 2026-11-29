#include <iostream>
#include <fstream>
#include <string>

#include "Product.h"
#include "Counter.h"
#include "Customer.h"
#include "CustomerCart.h"
#include "Operation.h"
#include "Transaction.h"
#include "SortedProducts.h"
using namespace std;

int main() {
    ifstream file("input.txt");
    string line;
    OperationQueue operations;
    ProductList products;
    if (file.is_open())
    {
        while (getline(file, line)) { operations.enqueue(line); }
        file.close();
    }

    while (!operations.isEmpty()) {
        string op = operations.Front();
        switch (op[0]) {
        case 'A':
            //Add a new product and its attribute
            break;
        case 'C':
            //Insert a customer who has entered
            break;
        case 'D':
            //Remove a product
            break;
        case 'F':
            //Find a product's ID
            break;
        case 'G':
            //Get product's name
            break;

        case 'L':
            //Consider customer leaves
            break;
        case 'M':
            //Update a product
            break;
        case 'O':
            //Sort the products according to the mentioned constraint
            break;
        case 'R':
            //Restock a product's stock
            break;
        case 'U':
            //Urgent escalation
            break;
        case 'Z':
            //Undo last transaction occured
            break;
        default:
            cout << "An unindentified operation has been logged with no prior clear instruction for it" << endl;
        }
    }
}