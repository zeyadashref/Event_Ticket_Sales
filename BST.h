#include <iostream>
#include <string>
#include <limits>
#include <cstdlib>
using namespace std;

// One node represents a single ticket in the BST
class TicketNode {
public:
    int ticketCode; // unique key used to order the tree
    int eventId;
    string seat;
    string status; // ACTIVE or VOIDED
    TicketNode* left;
    TicketNode* right;

    TicketNode(int code, int event, string seatName, string ticketStatus = "ACTIVE") {
        ticketCode = code;
        eventId = event;
        seat = seatName;
        status = ticketStatus;
        left = NULL;
        right = NULL;
    }
};

// Binary Search Tree ordered by ticketCode
class TicketBST {
private:
    TicketNode* root;

    // Insert a new ticket; ignore duplicates
    TicketNode* insertNode(TicketNode* current, int code, int event, string seatName, string ticketStatus, bool& inserted) {
        if (current == NULL) {
            inserted = true;
            return new TicketNode(code, event, seatName, ticketStatus);
        }

        if (code < current->ticketCode) {
            current->left = insertNode(current->left, code, event, seatName, ticketStatus, inserted);
        } else if (code > current->ticketCode) {
            current->right = insertNode(current->right, code, event, seatName, ticketStatus, inserted);
        } else {
            // duplicate ticket code is not allowed
            inserted = false;
        }
        return current;
    }

    // Find a ticket by its code
    TicketNode* searchNode(TicketNode* current, int code) {
        if (current == NULL || current->ticketCode == code) {
            return current;
        }
        if (code < current->ticketCode) {
            return searchNode(current->left, code);
        } else {
            return searchNode(current->right, code);
        }
    }

    // Smallest node in a subtree (used when deleting a node with 2 children)
    TicketNode* findMinimum(TicketNode* current) {
        while (current != NULL && current->left != NULL) {
            current = current->left;
        }
        return current;
    }

    // Remove a node from the tree (0, 1, or 2 children)
    TicketNode* deleteNode(TicketNode* current, int code, bool& deleted) {
        if (current == NULL) {
            deleted = false;
            return NULL;
        }

        if (code < current->ticketCode) {
            current->left = deleteNode(current->left, code, deleted);
        } else if (code > current->ticketCode) {
            current->right = deleteNode(current->right, code, deleted);
        } else {
            deleted = true;

            // Case 1 & 2: no left child (or leaf node)
            if (current->left == NULL) {
                TicketNode* temp = current->right;
                delete current;
                return temp;
            }

            // Case 2: no right child
            if (current->right == NULL) {
                TicketNode* temp = current->left;
                delete current;
                return temp;
            }

            // Case 3: two children -> replace with smallest node on the right
            TicketNode* smallestRight = findMinimum(current->right);
            current->ticketCode = smallestRight->ticketCode;
            current->eventId = smallestRight->eventId;
            current->seat = smallestRight->seat;
            current->status = smallestRight->status;

            bool tempFlag = false;
            current->right = deleteNode(current->right, smallestRight->ticketCode, tempFlag);
        }
        return current;
    }

    // Left -> Root -> Right (prints sorted by ticketCode)
    void printInorder(TicketNode* current) {
        if (current == NULL) return;
        printInorder(current->left);
        cout << "Ticket Code: " << current->ticketCode
             << " | Event ID: " << current->eventId
             << " | Seat: " << current->seat
             << " | Status: " << current->status << endl;
        printInorder(current->right);
    }

    // Root -> Left -> Right
    void printPreorder(TicketNode* current) {
        if (current == NULL) return;
        cout << "Ticket Code: " << current->ticketCode
             << " | Event ID: " << current->eventId
             << " | Seat: " << current->seat
             << " | Status: " << current->status << endl;
        printPreorder(current->left);
        printPreorder(current->right);
    }

public:
    TicketBST() {
        root = NULL;
    }

    bool addTicket(int code, int event, string seatName, string ticketStatus = "ACTIVE") {
        bool inserted = false;
        root = insertNode(root, code, event, seatName, ticketStatus, inserted);
        return inserted;
    }

    TicketNode* searchTicket(int code) {
        return searchNode(root, code);
    }

    // Marks ticket as VOIDED without removing it from the tree
    bool updateStatus(int code, string newStatus) {
        TicketNode* target = searchNode(root, code);
        if (target == NULL) {
            return false;
        }
        target->status = newStatus;
        return true;
    }

    bool removeTicket(int code) {
        bool deleted = false;
        root = deleteNode(root, code, deleted);
        return deleted;
    }

    void showInorder() {
        if (root == NULL) {
            cout << "BST is empty" << endl;
            return;
        }
        printInorder(root);
    }

    void showPreorder() {
        if (root == NULL) {
            cout << "BST is empty" << endl;
            return;
        }
        printPreorder(root);
    }
};
