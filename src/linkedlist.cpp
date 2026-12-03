
#include "../include/linkedlist.h"
#include <iostream>
using namespace std;


SupplierList::SupplierList()
    : head(nullptr), tail(nullptr), count(0) {}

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

bool SupplierList::isEmpty() const {
    return count == 0;
}

int SupplierList::size() const {
    return count;
}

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

    bool SupplierList::insert(const Supplier& s) {
        Node* current = head;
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
    
    bool SupplierList::remove(const string& supplierID) {
        if (head == nullptr) {
            return false;
        }
    
        if (head->data.supplierID == supplierID) {
            Node* removedNode = head;
            head = head->next;
    
            
            if (head == nullptr) {
                tail = nullptr;
            }
    
            delete removedNode;
            --count;
    
            return true;
        }
    
        Node* previous = head;
        Node* current = head->next;
    
        while (current != nullptr) {
            if (current->data.supplierID == supplierID) {
                previous->next = current->next;
    
                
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
        return false;
    }
    
    
    
        
    
        
    



    
