// bst.cpp  -  STUB created by Team Leader so the project compiles.
// TODO(Mohra - InvoiceBST): replace every function body with the real
// implementation. Keep the PUBLIC signatures exactly as in bst.h.
#include "../include/bst.h"

InvoiceBST::InvoiceBST() : root(nullptr), count(0) {}

InvoiceBST::~InvoiceBST() {
    destroy(root);
}

bool InvoiceBST::insert(const Invoice& inv) {
    (void)inv; // TODO: reject duplicate ID, count++
    return false;
}

bool InvoiceBST::search(const string& invoiceID, Invoice& result) const {
    (void)invoiceID; (void)result; // TODO
    return false;
}

bool InvoiceBST::remove(const string& invoiceID) {
    (void)invoiceID; // TODO: leaf / one child / two children, count--
    return false;
}

void InvoiceBST::inorder() const {
    std::cout << "[STUB] InvoiceBST::inorder() not implemented yet.\n";
}

void InvoiceBST::preorder() const {
    std::cout << "[STUB] InvoiceBST::preorder() not implemented yet.\n";
}

void InvoiceBST::postorder() const {
    std::cout << "[STUB] InvoiceBST::postorder() not implemented yet.\n";
}

int InvoiceBST::size() const { return count; }

int InvoiceBST::toArray(Invoice arr[], int capacity) const {
    (void)arr; (void)capacity; // TODO: call toArrayRec(root, arr, capacity, index)
    return 0;
}

void InvoiceBST::destroy(Node* node) {
    (void)node; // TODO: post-order delete
}

void InvoiceBST::inorderRec(Node* node) const {
    (void)node; // TODO
}

void InvoiceBST::preorderRec(Node* node) const {
    (void)node; // TODO
}

void InvoiceBST::postorderRec(Node* node) const {
    (void)node; // TODO
}

void InvoiceBST::toArrayRec(Node* node, Invoice arr[], int capacity, int& index) const {
    (void)node; (void)arr; (void)capacity; (void)index; // TODO: inorder copy
}
