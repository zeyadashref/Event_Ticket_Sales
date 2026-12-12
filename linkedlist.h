#pragma once
#include <iostream>
#include <string>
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
