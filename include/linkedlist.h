// =====================================================================
//  linkedlist.h  -  Manual Singly Linked List of Suppliers
//  OWNER: Dmianah Amgad (SupplierList) Branch: feature/linkedlist
//
//  Suppliers = companies the factory buys from (fabric, thread,
//  buttons, zippers...). supplierID is unique.
//
//  RULES FOR THE OWNER:
//   - The PUBLIC section is frozen. You own the PRIVATE section.
//   - You MAY add private helpers (e.g. a tail pointer).
//   - Check memory: destructor deletes every node, no dangling pointers.
//   - No std::list / std::forward_list / std::vector.
//
//  Expected complexity: insert O(n) (duplicate check), remove O(n),
//                       search O(n), display O(n), size/isEmpty O(1)
// =====================================================================

#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include "models.h"

struct SupplierList {
public:
    // Constructor: creates an empty list
    SupplierList();

    // Destructor: frees all nodes
    ~SupplierList();

    // Adds a supplier at the end of the list
    bool insert(const Supplier& s);

    // Deletes a supplier using its ID
    bool remove(const string& supplierID);

    // Searches for a supplier using its ID
    bool search(const string& supplierID, Supplier& result) const;

    // Displays all suppliers
    void display() const;

    // Returns the number of suppliers
    int size() const;

    // Checks whether the list is empty
    bool isEmpty() const;

    // Prevents copying the list
    SupplierList(const SupplierList&) = delete;     //SupplierList list2 = list1; // error
    SupplierList& operator=(const SupplierList&) = delete;   //list2 = list1; // error

private:
    struct Node {
        Supplier data;
        Node* next;

    };

    Node* head;
    Node* tail;
    int count;
};

#endif // LINKEDLIST_H 

