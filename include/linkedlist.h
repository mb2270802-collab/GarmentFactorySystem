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

class SupplierList {
public:
    SupplierList();                // creates an empty list
    ~SupplierList();               // frees every node

    // Appends s at the END of the list (keeps insertion order).
    // Returns false if a supplier with the same supplierID already exists.
    bool insert(const Supplier& s);

    // Deletes the supplier with this ID (head, middle or tail).
    // Returns false if the ID is not found (or the list is empty).
    bool remove(const string& supplierID);

    // Copies the matching supplier into 'result'.
    // Returns false (result unchanged) if not found.
    bool search(const string& supplierID, Supplier& result) const;

    // Prints all suppliers with printSupplier() from models.h,
    // or "No suppliers." if the list is empty.
    void display() const;

    // ---- additions: count / empty-state info (official spec, section 04) ----

    // Number of suppliers. O(1) (keep 'count' updated in insert/remove).
    int size() const;

    // True if the list has no suppliers.
    bool isEmpty() const;

    SupplierList(const SupplierList&) = delete;
    SupplierList& operator=(const SupplierList&) = delete;

private:
    struct Node {
        Supplier data;
        Node*    next;
    };
    Node* head;                    // nullptr when empty
    int   count;
};

#endif // LINKEDLIST_H
