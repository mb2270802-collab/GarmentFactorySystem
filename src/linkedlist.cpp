
#include "../include/linkedlist.h"
#include <iostream>
using namespace std;

// Constructor
SupplierList::SupplierList() : head(nullptr), count(0) {}

// Destructor
SupplierList::~SupplierList() {
    Node* current = head;

    while (current != nullptr) {
        Node* nextNode = current->next;
        delete current;
        current = nextNode;
    }

    head = nullptr;
    count = 0;
}

// Check if list is empty
bool SupplierList::isEmpty() const {
    return count == 0;
}

// Return list size
int SupplierList::size() const {
    return count;
}

// Display all suppliers
void SupplierList::display() const {
    if (isEmpty()) {
        cout << "Supplier List is empty." << endl;
        return;
    }

    cout << "Supplier List:" << endl;

    Node* current = head;

    while (current != nullptr) {
        cout << "Supplier ID: " << current->data.supplierID << endl;
        cout << "Name: " << current->data.name << endl;
        cout << "Phone: " << current->data.phone << endl;
        cout << "-------------------" << endl;

        current = current->next;
    }
}

// Search for supplier by ID
bool SupplierList::search(
    const string& supplierID,
    Supplier& result
) const {
    Node* current = head;

    while (current != nullptr) {
        if (current->data.supplierID == supplierID) {
            result = current->data;
            return true;
        }

        current = current->next;
    }

    return false;
}

// Insert supplier at the end
bool SupplierList::insert(const Supplier& s) {
    // Reject duplicate supplier ID
    Node* current = head;

    while (current != nullptr) {
        if (current->data.supplierID == s.supplierID) {
            cout << "Duplicate supplier ID found: "
                 << s.supplierID << endl;
            return false;
        }

        current = current->next;
    }

    // Create new node
    Node* newNode = new Node{s, nullptr};

    // Insert into empty list
    if (head == nullptr) {
        head = newNode;
    } else {
        current = head;

        while (current->next != nullptr) {
            current = current->next;
        }

        current->next = newNode;
    }

    count++;
    return true;
}

// Remove supplier by ID
bool SupplierList::remove(const string& supplierID) {
    if (head == nullptr) {
        return false;
    }

    // Remove head
    if (head->data.supplierID == supplierID) {
        Node* temp = head;
        head = head->next;

        delete temp;
        count--;

        return true;
    }

    // Search for node to remove
    Node* current = head;

    while (current->next != nullptr) {
        if (current->next->data.supplierID == supplierID) {
            Node* temp = current->next;

            current->next = temp->next;

            delete temp;
            count--;

            return true;
        }

        current = current->next;
    }

    return false;
}


