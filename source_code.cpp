#include <iostream>
#include <string>
#include <limits>
#include <cstdlib>
using namespace std;

class seat {
    friend class event;
    int seatid;
    bool status;
    seat* next;

public:
    seat(int id) {
        seatid = id;
        status = false;
        next = nullptr;
    }
};

class event {
    friend class eventlist;
    int eventid;
    int seats;
    string eventname;
    string activitytype;
    string date;
    string time;
    double price;
    event* next;
    seat* seathead;

public:
    event(int id, const string& name, const string& type, const string& d, const string& t,
          double p, int s) {
        eventid = id;
        seats = s;
        eventname = name;
        activitytype = type;
        date = d;
        time = t;
        price = p;
        next = nullptr;
        seathead = nullptr;

        seat* tail = nullptr;
        for (int i = 1; i <= seats; i++) {
            seat* node = new seat(i);
            if (seathead == nullptr) {
                seathead = node;
                tail = node;
            } else {
                tail->next = node;
                tail = node;
            }
        }
    }

    int reservedcount() const {
        int count = 0;
        seat* p = seathead;
        while (p != nullptr) {
            if (p->status == true) {
                count++;
            }
            p = p->next;
        }
        return count;
    }

    double getprice() const {
        return price;
    }

    void displayseats() const {
        if (seathead == nullptr) {
            cout << "No seats available.\n";
            return;
        }
        seat* p = seathead;
        while (p != nullptr) {
            cout << "Seat ID: " << p->seatid << " | Status: ";
            if (p->status == true) {
                cout << "Reserved";
            } else {
                cout << "Available";
            }
            cout << '\n';
            p = p->next;
        }
    }

    bool reserveseat(int id) {
        if (id <= 0) {
            cout << "Invalid seat number.\n";
            return false;
        }
        seat* p = seathead;
        while (p != nullptr && p->seatid != id) {
            p = p->next;
        }
        if (p == nullptr) {
            cout << "Seat not found.\n";
            return false;
        }
        if (p->status == true) {
            cout << "Seat is already reserved.\n";
            return false;
        }
        p->status = true;
        return true;
    }

    bool cancelseat(int id) {
        seat* p = seathead;
        while (p != nullptr && p->seatid != id) {
            p = p->next;
        }
        if (p == nullptr) {
            return false;
        }
        if (p->status == false) {
            return false;
        }
        p->status = false;
        return true;
    }

    void displayavailableseats() const {
        bool found = false;
        seat* p = seathead;
        while (p != nullptr) {
            if (p->status == false) {
                cout << "Seat ID: " << p->seatid << '\n';
                found = true;
            }
            p = p->next;
        }
        if (found == false) {
            cout << "No available seats.\n";
        }
    }

    ~event() {
        while (seathead != nullptr) {
            seat* temp = seathead;
            seathead = seathead->next;
            delete temp;
        }
    }
};

class eventlist {
    event* head;

public:
    eventlist() {
        head = nullptr;
    }

    event* serchevent(int id) const {
        event* p = head;
        while (p != nullptr) {
            if (p->eventid == id) {
                return p;
            }
            p = p->next;
        }
        return nullptr;
    }

    bool exists(int id) const {
        if (serchevent(id) != nullptr) {
            return true;
        } else {
            return false;
        }
    }

    void addevent(int id, const string& name, const string& type, const string& d, const string& t,
                  double price, int count) {
        event* node = new event(id, name, type, d, t, price, count);
        if (head == nullptr) {
            head = node;
            return;
        }
        event* p = head;
        while (p->next != nullptr) {
            p = p->next;
        }
        p->next = node;
    }

    bool updateEvent(int id, const string& name, const string& type, const string& d,
                     const string& t, double newPrice) {
        event* p = serchevent(id);
        if (p == nullptr) {
            return false;
        }
        if (name.empty() || type.empty() || d.empty() || t.empty() || newPrice < 0) {
            return false;
        }
        p->eventname = name;
        p->activitytype = type;
        p->date = d;
        p->time = t;
        p->price = newPrice;
        return true;
    }

    int size() const {
        int count = 0;
        event* p = head;
        while (p != nullptr) {
            count++;
            p = p->next;
        }
        return count;
    }

    void display() const {
        if (head == nullptr) {
            cout << "No events available.\n";
            return;
        }
        event* p = head;
        while (p != nullptr) {
            cout << "\nID: " << p->eventid;
            cout << "\nName: " << p->eventname;
            cout << "\nType: " << p->activitytype;
            cout << "\nDate: " << p->date;
            cout << "\nTime: " << p->time;
            cout << "\nPrice: " << p->price;
            cout << "\nSeats: " << p->seats;
            cout << "\nReserved: " << p->reservedcount();
            cout << "\n-------------------------\n";
            p = p->next;
        }
    }

    bool deletevent(int id) {
        event* p = head;
        event* prev = nullptr;
        while (p != nullptr && p->eventid != id) {
            prev = p;
            p = p->next;
        }
        if (p == nullptr) {
            return false;
        }
        if (prev == nullptr) {
            head = p->next;
        } else {
            prev->next = p->next;
        }
        delete p;
        return true;
    }

    void sortByPrice() {
        if (head == nullptr || head->next == nullptr) {
            return;
        }
        bool swapped;
        do {
            swapped = false;
            event* prev = nullptr;
            event* cur = head;
            while (cur != nullptr && cur->next != nullptr) {
                event* nxt = cur->next;
                if (cur->price > nxt->price) {
                    cur->next = nxt->next;
                    nxt->next = cur;
                    if (prev != nullptr) {
                        prev->next = nxt;
                    } else {
                        head = nxt;
                    }
                    prev = nxt;
                    swapped = true;
                } else {
                    prev = cur;
                    cur = nxt;
                }
            }
        } while (swapped == true);
    }

    ~eventlist() {
        while (head != nullptr) {
            event* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

struct Ticket {
    int ticketID;
    int customerID;
    int eventID;
    int seatID;
    double price;
    string status;
};

class TicketNode {
public:
    Ticket data;
    TicketNode* left;
    TicketNode* right;

    TicketNode(const Ticket& t) {
        data = t;
        left = nullptr;
        right = nullptr;
    }
};

class TicketBST {
    TicketNode* root;

    TicketNode* insertNode(TicketNode* p, const Ticket& t, bool& inserted) {
        if (p == nullptr) {
            inserted = true;
            return new TicketNode(t);
        }
        if (t.ticketID < p->data.ticketID) {
            p->left = insertNode(p->left, t, inserted);
        } else if (t.ticketID > p->data.ticketID) {
            p->right = insertNode(p->right, t, inserted);
        }
        return p;
    }

    TicketNode* searchNode(TicketNode* p, int id) const {
        if (p == nullptr) {
            return nullptr;
        }
        if (p->data.ticketID == id) {
            return p;
        }
        if (id < p->data.ticketID) {
            return searchNode(p->left, id);
        } else {
            return searchNode(p->right, id);
        }
    }

    TicketNode* minimum(TicketNode* p) const {
        while (p != nullptr && p->left != nullptr) {
            p = p->left;
        }
        return p;
    }

    TicketNode* deleteNode(TicketNode* p, int id, bool& deleted) {
        if (p == nullptr) {
            return nullptr;
        }
        if (id < p->data.ticketID) {
            p->left = deleteNode(p->left, id, deleted);
        } else if (id > p->data.ticketID) {
            p->right = deleteNode(p->right, id, deleted);
        } else {
            deleted = true;
            if (p->left == nullptr) {
                TicketNode* r = p->right;
                delete p;
                return r;
            }
            if (p->right == nullptr) {
                TicketNode* l = p->left;
                delete p;
                return l;
            }
            TicketNode* successor = minimum(p->right);
            p->data = successor->data;
            bool ignored = false;
            p->right = deleteNode(p->right, successor->data.ticketID, ignored);
        }
        return p;
    }

    int count(TicketNode* p) const {
        if (p == nullptr) {
            return 0;
        }
        return 1 + count(p->left) + count(p->right);
    }

    bool hasEvent(TicketNode* p, int id) const {
        if (p == nullptr) {
            return false;
        }
        if (p->data.eventID == id) {
            return true;
        }
        if (hasEvent(p->left, id) == true) {
            return true;
        }
        return hasEvent(p->right, id);
    }

    void print(TicketNode* p) const {
        if (p == nullptr) {
            return;
        }
        cout << "Ticket ID: " << p->data.ticketID;
        cout << " | Customer: " << p->data.customerID;
        cout << " | Event: " << p->data.eventID;
        cout << " | Seat: " << p->data.seatID;
        cout << " | Price: " << p->data.price;
        cout << " | Status: " << p->data.status << '\n';
    }

    void inorder(TicketNode* p) const {
        if (p == nullptr) {
            return;
        }
        inorder(p->left);
        print(p);
        inorder(p->right);
    }

    void preorder(TicketNode* p) const {
        if (p == nullptr) {
            return;
        }
        print(p);
        preorder(p->left);
        preorder(p->right);
    }

    void clear(TicketNode* p) {
        if (p == nullptr) {
            return;
        }
        clear(p->left);
        clear(p->right);
        delete p;
    }

public:
    TicketBST() {
        root = nullptr;
    }

    ~TicketBST() {
        clear(root);
    }

    TicketNode* searchTicket(int id) const {
        return searchNode(root, id);
    }

    bool addTicket(Ticket t) {
        if (t.ticketID <= 0 || t.customerID <= 0 || t.eventID <= 0 || t.seatID <= 0) {
            return false;
        }
        if (t.status.empty()) {
            t.status = "ACTIVE";
        }
        bool inserted = false;
        root = insertNode(root, t, inserted);
        return inserted;
    }

    bool removeTicket(int id) {
        bool deleted = false;
        root = deleteNode(root, id, deleted);
        return deleted;
    }

    bool hasTicketsForEvent(int id) const {
        return hasEvent(root, id);
    }

    int size() const {
        return count(root);
    }

    void showInorder() const {
        if (root == nullptr) {
            cout << "BST is empty.\n";
        } else {
            inorder(root);
        }
    }

    void showPreorder() const {
        if (root == nullptr) {
            cout << "BST is empty.\n";
        } else {
            preorder(root);
        }
    }
};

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
