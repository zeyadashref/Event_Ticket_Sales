
#pragma once
#include<iostream>
#include<string>
using namespace std;

class seat{
private:
    friend class event;
    int seatid;
    bool status;
    seat* next;

public:
    seat(int id){
        seatid = id;
        status = false;
        next = nullptr;
    }
};

class event {
private:
    friend class eventlist;
    int eventid;
    string eventname;
    string activitytype;
    string date;
    string time;
    double price;
    event* next;
    int seats;
    seat* seathead;

public:
    event(int id, string name, string type,
          string d, string t, double p, int s) {

        eventid = id;
        eventname = name;
        activitytype = type;
        date = d;
        time = t;
        price = p;
        seats = s;
        next = nullptr;
        seathead = nullptr;

        for(int i = 1; i <= seats; i++){

            seat* newseat = new seat(i);

            if(seathead == nullptr){
                seathead = newseat;
            }
            else{
                seat* current = seathead;

                while(current->next != nullptr){
                    current = current->next;
                }

                current->next = newseat;
            }
        }
    }

    void displayseats(){

        if(seathead == nullptr){
            cout << "No seats available" << endl;
            return;
        }

        seat* current = seathead;

        while(current != nullptr){

            cout << "Seat ID: " << current->seatid << endl;

            if(current->status == false){
                cout << "Status: Available" << endl;
            }
            else{
                cout << "Status: Reserved" << endl;
            }

            cout << "-------------------------" << endl;

            current = current->next;
        }
    }

    void reserveseat(int id){

        if(seathead == nullptr){
            cout << "No seats available" << endl;
            return;
        }

        seat* current = seathead;

        while(current != nullptr && current->seatid != id){
            current = current->next;
        }

        if(current == nullptr){
            cout << "Seat not found" << endl;
            return;
        }

        if(current->status == true){
            cout << "Seat is already reserved" << endl;
            return;
        }

        current->status = true;
        cout << "Seat reserved successfully" << endl;
    }

    void cancelseat(int id){

        if(seathead == nullptr){
            cout << "No seats available" << endl;
            return;
        }

        seat* current = seathead;

        while(current != nullptr && current->seatid != id){
            current = current->next;
        }

        if(current == nullptr){
            cout << "Seat not found" << endl;
            return;
        }

        if(current->status == false){
            cout << "Seat is already available" << endl;
            return;
        }

        current->status = false;
        cout << "Reservation cancelled successfully" << endl;
    }

    void displayavailableseats(){

        if(seathead == nullptr){
            cout << "No seats available" << endl;
            return;
        }

        seat* current = seathead;
        bool found = false;

        while(current != nullptr){

            if(current->status == false){
                cout << "Seat ID: " << current->seatid << endl;
                found = true;
            }

            current = current->next;
        }

        if(found == false){
            cout << "No available seats" << endl;
        }
    }

    ~event(){

        seat* current = seathead;

        while(current != nullptr){

            seat* temp = current;
            current = current->next;
            delete temp;
        }
    }
};

class eventlist {
private:
    event* head;

public:
    eventlist(){
        head = nullptr;
    }

    void addevent(int id, string name, string type,
                  string d, string t, double p, int s){

        event* newevent = new event(id, name, type, d, t, p, s);

        if(head == nullptr){
            head = newevent;
        }
        else{
            event* current = head;

            while(current->next != nullptr){
                current = current->next;
            }

            current->next = newevent;
        }
    }

    void display(){

        if(head == nullptr){
            cout << "we have no any event" << endl;
        }
        else{
            for(event* i = head; i != nullptr; i = i->next){

                cout << "ID: " << i->eventid << endl
                     << "Name: " << i->eventname << endl
                     << "Type: " << i->activitytype << endl
                     << "date: " << i->date << endl
                     << "time: " << i->time << endl
                     << "price: " << i->price << endl
                     << "seats: " << i->seats << endl
                     << "-------------------------" << endl;
            }
        }
    }

    void deletevent(int id){

        if(head == nullptr){
            cout << "no events yet" << endl;
            return;
        }

        if(head->eventid == id){

            event* temp = head;
            head = head->next;
            delete temp;
            return;
        }

        event* current = head;
        event* pre = nullptr;

        while(current != nullptr && current->eventid != id){
            pre = current;
            current = current->next;
        }

        if(current == nullptr){
            cout << "Event not found" << endl;
            return;
        }

        pre->next = current->next;
        delete current;
    }

    event* serchevent(int id){

        if(head == nullptr){
            cout << "no event yet" << endl;
            return nullptr;
        }

        for(event* i = head; i != nullptr; i = i->next){

            if(i->eventid == id){
                cout << "Event found" << endl;
                return i;
            }
        }

        cout << "Event not found" << endl;
        return nullptr;
    }

    ~eventlist(){

        event* current = head;

        while(current != nullptr){

            event* temp = current;
            current = current->next;
            delete temp;
        }
    }
};
