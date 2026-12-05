#ifndef STACK_H
#define STACK_H
#include <iostream>
#include "Models.h"
using namespace std;

class Stack {
private:
    Ticket stack[100];
    int top = -1;
    int n = 100;

public:
    bool isEmpty() {
        return top == -1;
    }

    bool isFull() {
        return (top == n - 1);
    }

    void push(Ticket val) {
        if (top >= n - 1)
            cout << "Stack Overflow" << endl;
        else {
            top++;
            stack[top] = val;
        }
    }

    Ticket pop() {
        if (top <= -1) {
            cout << "Stack Underflow" << endl;
            Ticket t = {-1, 0, 0, 0, 0};
            return t;
        }
        else {
            Ticket t = stack[top];
            top--;
            return t;
        }
    }

    void peek() {
        if (top == -1) {
            cout << "Stack is empty!" << endl;
        } else {
            cout << stack[top].ticketID << " " << stack[top].customerID << " "
                 << stack[top].eventID << " " << stack[top].seatID << " "
                 << stack[top].price << "\n";
        }
    }

    void display() {
        if (top == -1) {
            cout << "Stack is empty.\n";
        } else {
            cout << "Stack elements (top to bottom):\n";
            for (int i = top; i >= 0; i--) {
                cout << stack[i].ticketID << " " << stack[i].customerID << " "
                     << stack[i].eventID << " " << stack[i].seatID << " "
                     << stack[i].price << "\n";
            }
        }
    }
};

#endif
