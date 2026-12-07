#include "../include/bst.h"
using namespace std;

InvoiceBST::InvoiceBST() : root(nullptr), count(0) {}

InvoiceBST::~InvoiceBST() {
    destroy(root);
}

bool InvoiceBST::insert(const Invoice& inv) {
    Node* current = root;
    Node* parent = nullptr;

    while (current != nullptr) {
        parent = current;

        if (inv.invoiceID < current->data.invoiceID) {
            current = current->left;
        } else if (inv.invoiceID > current->data.invoiceID) {
            current = current->right;
        } else {
            return false;
        }
    }

    Node* newNode = new Node{inv, nullptr, nullptr};

    if (parent == nullptr) {
        root = newNode;
    } else if (inv.invoiceID < parent->data.invoiceID) {
        parent->left = newNode;
    } else {
        parent->right = newNode;
    }

    count++;
    return true;
}

bool InvoiceBST::search(const string& invoiceID, Invoice& result) const {
    Node* current = root;

    while (current != nullptr) {
        if (invoiceID == current->data.invoiceID) {
            result = current->data;
            return true;
        } else if (invoiceID < current->data.invoiceID) {
            current = current->left;
        } else {
            current = current->right;
        }
    }

    return false;
}

bool InvoiceBST::remove(const string& invoiceID) {
    Node* current = root;
    Node* parent = nullptr;

    while (current != nullptr && current->data.invoiceID != invoiceID) {
        parent = current;

        if (invoiceID < current->data.invoiceID) {
            current = current->left;
        } else {
            current = current->right;
        }
    }

    if (current == nullptr) {
        return false;
    }

    if (current->left != nullptr && current->right != nullptr) {
        Node* successorParent = current;
        Node* successor = current->right;

        while (successor->left != nullptr) {
            successorParent = successor;
            successor = successor->left;
        }

        current->data = successor->data;
        parent = successorParent;
        current = successor;
    }

    Node* child = current->left;

    if (child == nullptr) {
        child = current->right;
    }

    if (parent == nullptr) {
        root = child;
    } else if (parent->left == current) {
        parent->left = child;
    } else {
        parent->right = child;
    }

    delete current;
    --count;
    return true;
}

void InvoiceBST::inorder() const {
    if (root == nullptr) {
        cout << "No invoices.\n";
        return;
    }

    printInvoiceTableHeader();
    inorderRec(root);
}

void InvoiceBST::preorder() const {
    if (root == nullptr) {
        cout << "No invoices.\n";
        return;
    }

    printInvoiceTableHeader();
    preorderRec(root);
}

void InvoiceBST::postorder() const {
    if (root == nullptr) {
        cout << "No invoices.\n";
        return;
    }

    printInvoiceTableHeader();
    postorderRec(root);
}

int InvoiceBST::size() const {
    return count;
}

int InvoiceBST::toArray(Invoice arr[], int capacity) const {
    if (capacity <= 0 || arr == nullptr) {
        return 0;
    }

    int index = 0;
    toArrayRec(root, arr, capacity, index);

    return index;
}

void InvoiceBST::destroy(Node* node) {
    if (node == nullptr) {
        return;
    }

    destroy(node->left);
    destroy(node->right);
    delete node;
}

void InvoiceBST::inorderRec(Node* node) const {
    if (node == nullptr) {
        return;
    }

    inorderRec(node->left);
    printInvoiceRow(node->data);
    inorderRec(node->right);
}

void InvoiceBST::preorderRec(Node* node) const {
    if (node == nullptr) {
        return;
    }

    printInvoiceRow(node->data);
    preorderRec(node->left);
    preorderRec(node->right);
}

void InvoiceBST::postorderRec(Node* node) const {
    if (node == nullptr) {
        return;
    }

    postorderRec(node->left);
    postorderRec(node->right);
    printInvoiceRow(node->data);
}

void InvoiceBST::toArrayRec(Node* node, Invoice arr[], int capacity, int& index) const {
    if (node == nullptr || index >= capacity) {
        return;
    }

    toArrayRec(node->left, arr, capacity, index);

    if (index < capacity) {
        arr[index] = node->data;
        index++;
    }

    toArrayRec(node->right, arr, capacity, index);
}
