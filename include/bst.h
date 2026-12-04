#ifndef BST_H
#define BST_H

#include "models.h"

struct InvoiceBST {
public:
    InvoiceBST();
    ~InvoiceBST();

    bool insert(const Invoice& inv);
    bool search(const std::string& invoiceID, Invoice& result) const;
    bool remove(const std::string& invoiceID);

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

#endif
