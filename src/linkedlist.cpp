
#include "../include/linkedlist.h"

#include <iostream>

using namespace std;

// Constructor
SupplierList::SupplierList()
    : head(nullptr), tail(nullptr), count(0) {}

// Destructor
SupplierList::~SupplierList() {
    Node* current = head;

    while (current != nullptr) {
        Node* nextNode = current->next;
        delete current;
        current = nextNode;
    }

    head = nullptr;
    tail = nullptr;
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
        cout << "No suppliers." << endl;
        return;
    }

    Node* current = head;

    while (current != nullptr) {
        printSupplier(current->data);
        current = current->next;
    }
}

// Search for supplier by ID
bool SupplierList::search(
    const string& supplierID, Supplier& result) const {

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
    Node* current = head;

    // Reject duplicate supplier IDs.
    while (current != nullptr) {
        if (current->data.supplierID == s.supplierID) {
            return false;
        }

        current = current->next;
    }

    Node* newNode = new Node{s, nullptr};

    if (head == nullptr) {
        head = newNode;
        tail = newNode;
    } else {
        tail->next = newNode;
        tail = newNode;
    }

    ++count;
    return true;
}

// Remove supplier by ID
bool SupplierList::remove(const string& supplierID) {
    if (head == nullptr) {
        return false;
    }

    // Case 1: Remove head.
    if (head->data.supplierID == supplierID) {
        Node* removedNode = head;
        head = head->next;

        // If the list became empty, tail must also be nullptr.
        if (head == nullptr) {
            tail = nullptr;
        }

        delete removedNode;
        --count;

        return true;
    }

    // Case 2: Remove middle or tail.
    Node* previous = head;
    Node* current = head->next;

    while (current != nullptr) {
        if (current->data.supplierID == supplierID) {
            previous->next = current->next;

            // If the removed node was tail, update tail.
            if (current == tail) {
                tail = previous;
            }

            delete current;
            --count;

            return true;
        }

        previous = current;
        current = current->next;
    }

    // Supplier ID was not found.
    return false;
}
