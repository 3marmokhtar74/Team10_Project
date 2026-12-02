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
    ifstream file("input3.txt");
    string line;
    OperationQueue operations;
    ProductList products;
	Customers customers;
	TransactionStack transactions;
    if (file.is_open())
    {
        int NoOfCounters, PAY, BAG, PE, PS, AutoE, regConunters = 0, expCounters = 0, NoOfProducts, EVENTS;
		file >> NoOfCounters >> PAY >> BAG >> PE >> PS;
        RegularCounter** regularCounters = new RegularCounter * [NoOfCounters];
        ExpressCounter** expressCounter = new ExpressCounter * [NoOfCounters];
        for (int i = 0; i < NoOfCounters; i++) {
            regularCounters[i] = nullptr;
            expressCounter[i] = nullptr;
        }
        for(int i = 0; i < NoOfCounters; i++) {
            string counterType;
            int openTime, breakTime, breakDuration;
            file >> counterType >> openTime >> breakTime >> breakDuration;
            if (counterType == "S") {
                regularCounters[regConunters] = new RegularCounter(openTime, breakTime, breakDuration);
                regConunters++;
            }
            else if (counterType == "E") {
                expressCounter[expCounters] = new ExpressCounter(openTime, breakTime, breakDuration);
                expCounters++;
            }
		}
		file >> AutoE >> NoOfProducts;
        for(int i = 0; i < NoOfProducts; i++) {
            int id, price, stock;
            string name, category;
            file >> id >> name >> category >> price >> stock;
            products.Add(id, name, category, price, stock);
		}
        //Note: The current operations that will be executed are the ones which can be be implemented by the current functions for this checkpoint.
		file >> EVENTS;
        for (int i = 0; i < EVENTS; i++) {
            char op;
            file >> op;
            switch (op) {
            case 'A': {
                int id, price, stock, TS;
                string name, category;
                file >> TS >> id >> name >> category >> price >> stock;
                products.Add(id, name, category, price, stock);
                operations.enqueue("A " + to_string(TS) + " " + to_string(id) + " " + name + " " + category + " " + to_string(price) + " " + to_string(stock));
                break;
            }
            case 'C': {
                int customerID, checkInTime, numItems;
                char customerType;
				file >> customerType >> checkInTime >> customerID >> numItems;
                if (customerType == 'R') {
                    CustomerCart* cart = new CustomerCart();
                    for (int j = 0; j < numItems; j++) {
                        int productID, quantity;
                        file >> productID >> quantity;
                        Product* product = products.Find(productID);
                        if (product != nullptr) {
                            cart->Push(product, quantity);
                        }
                    }
                    Customer* customer = new Customer(customerID, R, checkInTime, cart, numItems);
					customers.push_front(customer);
                }
                else if (customerType == 'E') {
                    CustomerCart* cart = new CustomerCart();
                    for (int j = 0; j < numItems; j++) {
                        int productID, quantity;
                        file >> productID >> quantity;
                        Product* product = products.Find(productID);
                        if (product != nullptr) {
                            cart->Push(product, quantity);
                        }
                    }
                    Customer* customer = new Customer(customerID, E, checkInTime, cart, numItems);
					customers.push_front(customer);
				}
				operations.enqueue("C " + to_string(checkInTime) + " " + to_string(customerID) + " " + customerType + " " + to_string(numItems));
                break;
            }
            case 'D': {
				int productID, TS;
				file >> TS >> productID;
				products.Remove(productID);
				operations.enqueue("D " + to_string(TS) + " " + to_string(productID));
                break;
            }
            case 'F': {
				int productID, TS;
				file >> TS >> productID;
				Product* foundProd= products.Find(productID);
				operations.enqueue("F " + to_string(TS) + " " + to_string(productID));
                break;
            }
            case 'G': {
				int TS;
				string productName;
				file >> TS >> productName;
				Product* gotProd = products.Get(productName);
				operations.enqueue("G " + to_string(TS) + " " + productName);
                break;
            }
            case 'L': {
				int customerID, TS;
				file >> TS >> customerID;
				customers.remove(customerID);
				operations.enqueue("L " + to_string(TS) + " " + to_string(customerID));
                break;
            }
            case 'M': {
				int productID, TS, price, stock;
				file >> TS >> productID >> price >> stock;
				Product* prod = products.Find(productID);
                if (prod != nullptr) {
                    prod->set_price(price);
                    prod->set_stock(stock);
				}
				operations.enqueue("M " + to_string(TS) + " " + to_string(productID) + " " + to_string(price) + " " + to_string(stock));
                break;
            }
            case 'O': {
                int TS;
                string key, order;
				file >> TS >> key >> order;
				operations.enqueue("O " + to_string(TS) + " " + key + " " + order);
                break;
            }
            case 'R': {
				int productID, TS, stock;
				file >> TS >> productID >> stock;
				Product* prod = products.Find(productID);
				prod->set_stock(prod->get_stock() + stock);
				operations.enqueue("R " + to_string(TS) + " " + to_string(productID) + " " + to_string(stock));
                break;
            }
            case 'U': {
				int customerID, TS;
				file >> TS >> customerID;
				operations.enqueue("U " + to_string(TS) + " " + to_string(customerID));
                break;
            }
            case 'Z': {
                int TS;
				file >> TS;
				transactions.pop();
				operations.enqueue("Z " + to_string(TS));
                break;
            }
            default: {
                cout << "An unindentified operation has been logged with no prior clear instruction for it" << endl;
                break;
            }
            }
        }
        file.close();
    }
    else {
		cout << "Unable to open file" << endl;
    }

    while (!operations.isEmpty())
    {
        string op = operations.Front();
		cout << op << endl;
		operations.dequeue();
    }
}