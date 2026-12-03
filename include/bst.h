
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
public:
    InvoiceBST();                  // creates an empty tree
    ~InvoiceBST();                 // frees every node (post-order delete)

    // ---------------- agreed interface (PDF) ----------------

    // Inserts a copy of inv using inv.invoiceID as the key.
    // Returns false (tree unchanged) if the ID already exists.
    bool insert(const Invoice& inv);

    // Copies the invoice with this ID into 'result'.
    // Returns false (result unchanged) if not found.
    bool search(const string& invoiceID, Invoice& result) const;

    // Deletes the invoice with this ID. Must handle all 3 cases:
    // leaf, one child, two children (use inorder successor).
    // Returns false if not found.
    bool remove(const string& invoiceID);

    // Prints all invoices sorted by ID (Left-Root-Right) as table rows
    // using printInvoiceTableHeader()/printInvoiceRow() from models.h.
    // Prints "No invoices." if empty.
    void inorder() const;

    // Prints all invoices in Root-Left-Right order (shows tree shape).
    // Prints "No invoices." if empty.
    void preorder() const;

    // Prints all invoices in Left-Right-Root order (children before parent;
    // the same order the destructor deletes nodes in).
    // Prints "No invoices." if empty.  (Added by approved verification list.)
    void postorder() const;

    // ------- additions (needed for Reports + course algorithm) -------

    // Number of invoices in the tree. O(1) (keep 'count' updated in
    // insert/remove).
    int size() const;

    // Copies the invoices in INORDER (sorted by ID) into arr[0..capacity-1].
    // Returns how many were copied (never more than capacity).
    // capacity <= 0 -> copies nothing, does not touch arr, returns 0
    // (clarification H1 in docs/DESIGN_DECISIONS.md; tested by BS-13).
    // Usage by InvoiceManager:
    //     int n = bst.size();
    //     Invoice* arr = new Invoice[n];
    //     n = bst.toArray(arr, n);
    //     ... sort / search / sum ...
    //     delete[] arr;
    int toArray(Invoice arr[], int capacity) const;

    InvoiceBST(const InvoiceBST&) = delete;
    InvoiceBST& operator=(const InvoiceBST&) = delete;

private:
    struct Node {
        Invoice data;
        Node*   left;
        Node*   right;
    };
    Node* root;                    // nullptr when empty
    int   count;                   // number of nodes

    // Suggested recursive helpers (implement or replace with your own)
    void destroy(Node* node);
    void inorderRec(Node* node) const;
    void preorderRec(Node* node) const;
    void postorderRec(Node* node) const;
    void toArrayRec(Node* node, Invoice arr[], int capacity, int& index) const;
};

#endif // BST_H
