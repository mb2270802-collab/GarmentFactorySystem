// =====================================================================
//  bst.h  -  Manual Binary Search Tree of Invoices (key = invoiceID)
//  OWNER: Mohra Adel (InvoiceBST)    Branch: feature/bst
//
//  This is the MAIN storage of all invoices. Keys are compared as
//  strings, so IDs must have a fixed width ("INV-001", "INV-010") to
//  sort naturally ("INV-10" < "INV-2" as strings!).
//
//  NOTE: there is no update() on purpose. InvoiceManager edits an
//  invoice by remove(id) then insert(updatedInvoice).
//
//  RULES FOR THE OWNER:
//   - The PUBLIC section is frozen. You own the PRIVATE section.
//   - You MAY add more private (recursive) helpers.
//   - No std::map / std::set / any ready-made tree.
//
//  Complexity: insert/search/remove O(h). O(log n) for random keys, but
//              O(n) in OUR normal use: IDs are created in increasing order
//              (INV-001, INV-002, ...), so each new node goes right and the
//              tree becomes a chain. (Known limitation; AVL would fix it.)
//              inorder/preorder/postorder/toArray O(n), size O(1).
// =====================================================================
#ifndef BST_H
#define BST_H

#include "models.h"

struct InvoiceBST {
    // Public interface
    InvoiceBST();
    ~InvoiceBST();

    bool insert(const Invoice& inv);
    bool search(const string& invoiceID, Invoice& result) const;
    bool remove(const string& invoiceID);

    void inorder() const;
    void preorder() const;
    void postorder() const;

    int size() const;
    int toArray(Invoice arr[], int capacity) const;

    InvoiceBST(const InvoiceBST&) = delete;
    InvoiceBST& operator=(const InvoiceBST&) = delete;

private:
    struct Node {
        Invoice data;
        Node* left;
        Node* right;
    };

    Node* root;
    int count;

    void destroy(Node* node);
    void inorderRec(Node* node) const;
    void preorderRec(Node* node) const;
    void postorderRec(Node* node) const;
    void toArrayRec(Node* node, Invoice arr[], int capacity, int& index) const;
};

#endif // BST_H

