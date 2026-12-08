
#include <iostream>
#include <string>
using namespace std;

struct QueueNode {
    int customerID;
    string name;
    string phone;
    QueueNode* next;
};

class Queue {
private:
    QueueNode* frontPtr;
    QueueNode* rearPtr;

public:
    Queue() {
        frontPtr = NULL;
        rearPtr = NULL;
    }

    bool isEmpty() {
        return frontPtr == NULL;
    }

    void enqueue(int id, string customerName, string customerPhone) {
        if (id <= 0 || customerName == "" || customerPhone == "") {
            cout << "Invalid customer data!\n";
            return;
        }

        QueueNode* newNode = new QueueNode;

        newNode->customerID = id;
        newNode->name = customerName;
        newNode->phone = customerPhone;
        newNode->next = NULL;

        if (isEmpty()) {
            frontPtr = newNode;
            rearPtr = newNode;
        }
        else {
            rearPtr->next = newNode;
            rearPtr = newNode;
        }

        cout << "Customer " << customerName
             << " added to queue.\n";
    }

    void dequeue() {
        if (isEmpty()) {
            cout << "Queue is empty!\n";
            return;
        }

        QueueNode* temp = frontPtr;

        cout << "Serving & removing: "
             << frontPtr->name << "\n";

        frontPtr = frontPtr->next;

        if (frontPtr == NULL) {
            rearPtr = NULL;
        }

        delete temp;
    }

    void frontCustomer() {
        if (isEmpty()) {
            cout << "Queue is empty!\n";
            return;
        }

        cout << "Front Customer ID: "
             << frontPtr->customerID
             << " | Name: "
             << frontPtr->name
             << " | Phone: "
             << frontPtr->phone << endl;
    }

    int getFrontCustomerID() {
        if (isEmpty()) {
            return -1;
        }

        return frontPtr->customerID;
    }

    void display() {
        if (isEmpty()) {
            cout << "No customers waiting.\n";
            return;
        }

        QueueNode* curr = frontPtr;

        while (curr != NULL) {
            cout << "ID: " << curr->customerID
                 << " | Name: " << curr->name
                 << " | Phone: " << curr->phone
                 << endl;

            curr = curr->next;
        }
    }

    ~Queue() {
        while (!isEmpty()) {
            QueueNode* temp = frontPtr;
            frontPtr = frontPtr->next;
            delete temp;
        }

        rearPtr = NULL;
    }
};

