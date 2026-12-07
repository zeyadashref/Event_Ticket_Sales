#include <iostream>
#include "TicketBST.h"
using namespace std;
struct Ticket {
    int ticketID;
    int customerID;
    int eventID;
    int seatID;
    double price;
};

class Stack {
private:
    static const int n = 100;
    Ticket stack[n];
    int top = -1;

public:
    bool isEmpty() {
        return top == -1;
    }

    bool isFull() {
        return top == n - 1;
    }

    void push(Ticket val) {
        if (isFull()) {
            cout << "Stack Overflow\n";
        } else {
            top++;
            stack[top] = val;
            cout << "Ticket added successfully!\n";
        }
    }

    Ticket pop() {
        if (isEmpty()) {
            cout << "Stack Underflow\n";
            return {-1, 0, 0, 0, 0};
        }

        Ticket t = stack[top];
        top--;
        return t;
    }

    void peek() {
        if (isEmpty()) {
            cout << "Stack is empty!\n";
        } else {
            cout << "Top Ticket: "
                 << stack[top].ticketID << " "
                 << stack[top].customerID << " "
                 << stack[top].eventID << " "
                 << stack[top].seatID << " "
                 << stack[top].price << "\n";
        }
    }

    void display() {
        if (isEmpty()) {
            cout << "Stack is empty.\n";
        } else {
            cout << "Stack elements (top to bottom):\n";

            for (int i = top; i >= 0; i--) {
                cout << stack[i].ticketID << " "
                     << stack[i].customerID << " "
                     << stack[i].eventID << " "
                     << stack[i].seatID << " "
                     << stack[i].price << "\n";
            }
        }
    }
    
    
   void Cancel_Ticket(int ticketID, TicketBST& bst) {

    if (isFull()) {
        cout << "Stack is full" << endl;
        return;
    }

    TicketNode* found = bst.searchTicket(ticketID);

    if (found == NULL) {
        cout << "Ticket not found\n";
        return;
    }

    Ticket t = found->data;

    cout << "Ticket found!\n";

    if (bst.removeTicket(ticketID)) {
        push(t);
        cout << "Ticket Cancelled Successfully\n";
    }
    else {
        cout << "Deletion failed\n";
    }
}
void restoreLastTicket(TicketBST& bst) {

    if (isEmpty()) {
        cout << "No cancelled tickets to restore\n";
        return;
    }

    Ticket t = pop();

    if (bst.addTicket(t)) {
        cout << "Ticket restored successfully\n";
    }
    else {
        push(t);
        cout << "Could not restore ticket\n";
    }
}
void displayCancelledTickets() {

    if (isEmpty()) {
        cout << "No cancelled tickets\n";
        return;
    }

    cout << "Cancelled Tickets:\n";
    display();
}

};

int main() {

    Stack s;
    TicketBST bst;

    Ticket t1{1, 101, 201, 5, 250};
    Ticket t2{2, 102, 202, 6, 300};
    Ticket t3{3, 103, 203, 7, 350};

    bst.addTicket(t1);
    bst.addTicket(t2);
    bst.addTicket(t3);

    bst.showInorder();

    s.Cancel_Ticket(1, bst);
    s.Cancel_Ticket(2, bst);

    s.displayCancelledTickets();

    s.restoreLastTicket(bst);

    bst.showInorder();

    s.displayCancelledTickets();

    s.display();

    return 0;
}
