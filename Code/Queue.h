#pragma once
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
    QueueNode* frontPtr;
    QueueNode* rearPtr;

public:
    Queue() {
        frontPtr = nullptr;
        rearPtr = nullptr;
    }

    bool isEmpty() const {
        if (frontPtr == nullptr) {
            return true;
        } else {
            return false;
        }
    }

    bool containsCustomer(int id) const {
        QueueNode* p = frontPtr;
        while (p != nullptr) {
            if (p->customerID == id) {
                return true;
            }
            p = p->next;
        }
        return false;
    }

    int size() const {
        int n = 0;
        QueueNode* p = frontPtr;
        while (p != nullptr) {
            n++;
            p = p->next;
        }
        return n;
    }

    bool enqueue(int id, const string& name, const string& phone) {
        if (id <= 0 || name.empty() || phone.empty()) {
            cout << "Invalid customer data.\n";
            return false;
        }
        if (containsCustomer(id) == true) {
            cout << "Customer ID already exists in the waiting queue.\n";
            return false;
        }
        QueueNode* node = new QueueNode;
        node->customerID = id;
        node->name = name;
        node->phone = phone;
        node->next = nullptr;

        if (isEmpty() == true) {
            frontPtr = node;
            rearPtr = node;
        } else {
            rearPtr->next = node;
            rearPtr = node;
        }
        cout << "Customer added to waiting queue.\n";
        return true;
    }

    bool dequeue() {
        if (isEmpty() == true) {
            cout << "Queue is empty.\n";
            return false;
        }
        QueueNode* temp = frontPtr;
        cout << "Removed from queue: " << temp->name << '\n';
        frontPtr = frontPtr->next;
        if (frontPtr == nullptr) {
            rearPtr = nullptr;
        }
        delete temp;
        return true;
    }

    void frontCustomer() const {
        if (isEmpty() == true) {
            cout << "Queue is empty.\n";
            return;
        }
        cout << "Front Customer ID: " << frontPtr->customerID;
        cout << " | Name: " << frontPtr->name;
        cout << " | Phone: " << frontPtr->phone << '\n';
    }

    int getFrontCustomerID() const {
        if (isEmpty() == true) {
            return -1;
        } else {
            return frontPtr->customerID;
        }
    }

    void display() const {
        if (isEmpty() == true) {
            cout << "No customers waiting.\n";
            return;
        }
        QueueNode* p = frontPtr;
        while (p != nullptr) {
            cout << "ID: " << p->customerID;
            cout << " | Name: " << p->name;
            cout << " | Phone: " << p->phone << '\n';
            p = p->next;
        }
    }

    ~Queue() {
        while (frontPtr != nullptr) {
            QueueNode* temp = frontPtr;
            frontPtr = frontPtr->next;
            delete temp;
        }
        rearPtr = nullptr;
    }
};
