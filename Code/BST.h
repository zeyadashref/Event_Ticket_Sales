#pragma once
#include <iostream>
#include <string>
using namespace std;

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
