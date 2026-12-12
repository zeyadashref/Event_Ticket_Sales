#pragma once
#include <iostream>
#include "linkedlist.h"
#include "BST.h"
using namespace std;

class Stack {
    static const int CAPACITY = 100;
    Ticket items[CAPACITY];
    int top;

public:
    Stack() {
        top = -1;
    }

    bool isEmpty() const {
        if (top == -1) {
            return true;
        } else {
            return false;
        }
    }

    bool isFull() const {
        if (top == CAPACITY - 1) {
            return true;
        } else {
            return false;
        }
    }

    int size() const {
        return top + 1;
    }

    bool push(const Ticket& t) {
        if (isFull() == true) {
            return false;
        }
        top = top + 1;
        items[top] = t;
        return true;
    }

    Ticket pop() {
        if (isEmpty() == true) {
            Ticket emptyTicket = {0, 0, 0, 0, 0.0, ""};
            return emptyTicket;
        }
        Ticket t = items[top];
        top = top - 1;
        return t;
    }

    bool hasTicketsForEvent(int id) const {
        for (int i = 0; i <= top; i++) {
            if (items[i].eventID == id) {
                return true;
            }
        }
        return false;
    }

    void peek() const {
        if (isEmpty() == true) {
            cout << "Stack is empty.\n";
            return;
        }
        const Ticket& t = items[top];
        cout << "Last voided ticket: " << t.ticketID;
        cout << " | Customer: " << t.customerID;
        cout << " | Event: " << t.eventID;
        cout << " | Seat: " << t.seatID;
        cout << " | Price: " << t.price << '\n';
    }

    void display() const {
        if (isEmpty() == true) {
            cout << "Stack is empty.\n";
            return;
        }
        for (int i = top; i >= 0; i--) {
            cout << "Ticket ID: " << items[i].ticketID;
            cout << " | Customer: " << items[i].customerID;
            cout << " | Event: " << items[i].eventID;
            cout << " | Seat: " << items[i].seatID;
            cout << " | Price: " << items[i].price << '\n';
        }
    }

    void Cancel_Ticket(int id, TicketBST& bst, eventlist& events) {
        TicketNode* found = bst.searchTicket(id);
        if (found == nullptr) {
            cout << "Ticket not found.\n";
            return;
        }
        if (isFull() == true) {
            cout << "Cannot cancel: Stack is full.\n";
            return;
        }
        Ticket t = found->data;
        event* e = events.serchevent(t.eventID);
        if (e == nullptr) {
            cout << "Related event not found.\n";
            return;
        }
        t.status = "VOIDED";
        if (push(t) == false) {
            cout << "Could not save ticket.\n";
            return;
        }
        if (bst.removeTicket(id) == false) {
            pop();
            cout << "Could not remove ticket.\n";
            return;
        }
        e->cancelseat(t.seatID);
        cout << "Ticket cancelled successfully.\n";
    }

    void restoreLastTicket(TicketBST& bst, eventlist& events) {
        if (isEmpty() == true) {
            cout << "No cancelled tickets to restore.\n";
            return;
        }
        Ticket t = items[top];
        event* e = events.serchevent(t.eventID);
        if (e == nullptr) {
            cout << "Original event not found. Ticket remains in Stack.\n";
            return;
        }
        if (bst.searchTicket(t.ticketID) != nullptr) {
            cout << "Ticket ID already exists.\n";
            return;
        }
        if (e->reserveseat(t.seatID) == false) {
            cout << "Seat unavailable; ticket remains in Stack.\n";
            return;
        }
        t.status = "ACTIVE";
        if (bst.addTicket(t) == false) {
            e->cancelseat(t.seatID);
            cout << "Restore failed; ticket remains in Stack.\n";
            return;
        }
        pop();
        cout << "Ticket restored successfully.\n";
    }

    void displayCancelledTickets() const {
        if (isEmpty() == true) {
            cout << "No cancelled tickets.\n";
        } else {
            display();
        }
    }
};
