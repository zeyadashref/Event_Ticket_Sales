#include <iostream>
#include <string>
#include <limits>
#include <cstdlib>
#include "linkedlist.h"
#include "BST.h"
#include "Stack.h"
#include "Queue.h"
using namespace std;

bool bookTicket(int ticketID, int customerID, int eventID, int seatID, TicketBST& bst,
                eventlist& events, const Queue& q) {
    if (q.containsCustomer(customerID) == false) {
        cout << "Customer is not in the waiting queue.\n";
        return false;
    }
    if (ticketID <= 0 || customerID <= 0 || eventID <= 0 || seatID <= 0) {
        cout << "Invalid ID or seat number.\n";
        return false;
    }
    if (bst.searchTicket(ticketID) != nullptr) {
        cout << "Ticket ID already exists.\n";
        return false;
    }
    event* e = events.serchevent(eventID);
    if (e == nullptr) {
        cout << "Event not found. Booking failed.\n";
        return false;
    }
    if (e->reserveseat(seatID) == false) {
        cout << "Booking failed.\n";
        return false;
    }

    Ticket t;
    t.ticketID = ticketID;
    t.customerID = customerID;
    t.eventID = eventID;
    t.seatID = seatID;
    t.price = e->getprice();
    t.status = "ACTIVE";

    if (bst.addTicket(t) == false) {
        e->cancelseat(seatID);
        cout << "Could not add ticket to BST. Booking rolled back.\n";
        return false;
    }
    cout << "Ticket booked successfully.\n";
    return true;
}

void serveNextCustomer(int ticketID, int eventID, int seatID, Queue& q, TicketBST& bst,
                       eventlist& events) {
    if (q.isEmpty() == true) {
        cout << "No customers waiting.\n";
        return;
    }
    int customerID = q.getFrontCustomerID();
    bool booked = bookTicket(ticketID, customerID, eventID, seatID, bst, events, q);
    if (booked == true) {
        q.dequeue();
    }
}

int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail() == false) {
            return value;
        }
        if (cin.eof() == true) {
            exit(0);
        }
        cout << "Invalid input! Enter a whole number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double readDouble(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail() == false) {
            return value;
        }
        if (cin.eof() == true) {
            exit(0);
        }
        cout << "Invalid input! Enter a valid number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string readText(const string& prompt) {
    string value;
    do {
        cout << prompt;
        cin >> ws;
        getline(cin, value);
        if (value.empty()) {
            cout << "This field cannot be empty.\n";
        }
    } while (value.empty());
    return value;
}

int main() {
    eventlist events;
    Queue q;
    TicketBST bst;
    Stack s;
    int choice;

    do {
        cout << "\n===== EVENT TICKET SALES =====\n";
        cout << " 1. Add event\n";
        cout << " 2. Delete event\n";
        cout << " 3. Search event and show seats\n";
        cout << " 4. Show all events\n";
        cout << " 5. Add customer to queue\n";
        cout << " 6. Show front customer\n";
        cout << " 7. Show waiting customers\n";
        cout << " 8. Sell ticket to next customer\n";
        cout << " 9. Remove front customer\n";
        cout << "10. Search ticket by ID\n";
        cout << "11. Change ticket seat\n";
        cout << "12. Show tickets (Inorder)\n";
        cout << "13. Show tickets (Preorder)\n";
        cout << "14. Void ticket\n";
        cout << "15. Restore last voided ticket\n";
        cout << "16. Show last voided ticket\n";
        cout << "17. Show all voided tickets\n";
        cout << "18. Show counts\n";
        cout << "19. Sort events by price (Bubble Sort)\n";
        cout << "20. Update event details\n";
        cout << " 0. Exit\n";

        choice = readInt("Enter choice: ");

        switch (choice) {
        case 1: {
            int id = readInt("Event ID: ");
            if (id <= 0 || events.exists(id) == true) {
                cout << "Invalid or duplicate Event ID.\n";
                break;
            }
            string name = readText("Name: ");
            string type = readText("Type: ");
            string date = readText("Date: ");
            string time = readText("Time: ");
            double price = readDouble("Price: ");
            int seats = readInt("Number of seats: ");
            if (price < 0 || seats <= 0) {
                cout << "Invalid price or number of seats.\n";
                break;
            }
            events.addevent(id, name, type, date, time, price, seats);
            cout << "Event added successfully.\n";
            break;
        }
        case 2: {
            int id = readInt("Event ID: ");
            event* e = events.serchevent(id);
            if (e == nullptr) {
                cout << "Event not found.\n";
                break;
            }
            if (e->reservedcount() > 0 || bst.hasTicketsForEvent(id) == true ||
                s.hasTicketsForEvent(id) == true) {
                cout << "Cannot delete: this event has active or voided tickets.\n";
                break;
            }
            if (events.deletevent(id) == true) {
                cout << "Event deleted.\n";
            } else {
                cout << "Event deletion failed.\n";
            }
            break;
        }
        case 3: {
            int id = readInt("Event ID: ");
            event* e = events.serchevent(id);
            if (e != nullptr) {
                cout << "\nAll Seats:\n";
                e->displayseats();
                cout << "\nAvailable Seats:\n";
                e->displayavailableseats();
            } else {
                cout << "Event not found.\n";
            }
            break;
        }
        case 4:
            events.display();
            break;
        case 5: {
            int id = readInt("Customer ID: ");
            string name = readText("Name: ");
            string phone = readText("Phone: ");
            q.enqueue(id, name, phone);
            break;
        }
        case 6:
            q.frontCustomer();
            break;
        case 7:
            q.display();
            break;
        case 8: {
            if (q.isEmpty() == true) {
                cout << "No customers waiting.\n";
                break;
            }
            q.frontCustomer();
            int ticketID = readInt("Ticket code: ");
            int eventID = readInt("Event ID: ");
            int seatID = readInt("Seat number: ");
            serveNextCustomer(ticketID, eventID, seatID, q, bst, events);
            break;
        }
        case 9:
            q.dequeue();
            break;
        case 10: {
            int id = readInt("Ticket code: ");
            TicketNode* found = bst.searchTicket(id);
            if (found == nullptr) {
                cout << "Ticket not found.\n";
                break;
            }
            Ticket t = found->data;
            cout << "Ticket: " << t.ticketID;
            cout << " | Customer: " << t.customerID;
            cout << " | Event: " << t.eventID;
            cout << " | Seat: " << t.seatID;
            cout << " | Price: " << t.price;
            cout << " | Status: " << t.status << '\n';
            break;
        }
        case 11: {
            int id = readInt("Ticket code: ");
            TicketNode* found = bst.searchTicket(id);
            if (found == nullptr) {
                cout << "Ticket not found.\n";
                break;
            }
            event* e = events.serchevent(found->data.eventID);
            if (e == nullptr) {
                cout << "Related event not found.\n";
                break;
            }
            int newSeat = readInt("New seat number: ");
            if (newSeat == found->data.seatID) {
                cout << "Ticket already has this seat.\n";
                break;
            }
            if (e->reserveseat(newSeat) == true) {
                e->cancelseat(found->data.seatID);
                found->data.seatID = newSeat;
                cout << "Seat changed successfully.\n";
            } else {
                cout << "Seat was not changed.\n";
            }
            break;
        }
        case 12:
            bst.showInorder();
            break;
        case 13:
            bst.showPreorder();
            break;
        case 14: {
            int id = readInt("Ticket code: ");
            s.Cancel_Ticket(id, bst, events);
            break;
        }
        case 15:
            s.restoreLastTicket(bst, events);
            break;
        case 16:
            s.peek();
            break;
        case 17:
            s.displayCancelledTickets();
            break;
        case 18:
            cout << "Events: " << events.size() << '\n';
            cout << "Waiting customers: " << q.size() << '\n';
            cout << "Active tickets: " << bst.size() << '\n';
            cout << "Voided tickets: " << s.size() << '\n';
            break;
        case 19:
            events.sortByPrice();
            cout << "Events sorted by price.\n";
            events.display();
            break;
        case 20: {
            int id = readInt("Event ID: ");
            string name = readText("New name: ");
            string type = readText("New type: ");
            string date = readText("New date: ");
            string time = readText("New time: ");
            double newPrice = readDouble("New price: ");
            if (events.updateEvent(id, name, type, date, time, newPrice) == true) {
                cout << "Event updated successfully.\n";
            } else {
                cout << "Update failed. Check event ID and data.\n";
            }
            break;
        }
        case 0:
            cout << "Goodbye!\n";
            break;
        default:
            cout << "Invalid choice.\n";
        }
    } while (choice != 0);
    return 0;
}
