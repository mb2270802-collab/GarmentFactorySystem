#include "../include/bst.h"
#include <utility>
InvoiceBST::InvoiceBST() : root(nullptr), count(0) {}
InvoiceBST::~InvoiceBST() {
    destroy(root);
    root = nullptr;
    count = 0;
}


bool InvoiceBST::insert(const Invoice& inv) {
    if (root == nullptr) {
        Node* newNode = new Node{inv, nullptr, nullptr};
        root = newNode;
        count++;
        return true;
    }

    Node* current = root;
    Node* parent = nullptr;

    while (current != nullptr) {
        parent = current;

        if (inv.invoiceID < current->data.invoiceID) {
            current = current->left;
        }
        else if (inv.invoiceID > current->data.invoiceID) {
            current = current->right;
        }
        else {
            return false;
        }
    }

    Node* newNode = new Node{inv, nullptr, nullptr};

    if (inv.invoiceID < parent->data.invoiceID) {
        parent->left = newNode;
    }
    else {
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
        }
        else if (invoiceID < current->data.invoiceID) {
            current = current->left;
        }
        else {
            current = current->right;
        }
    }

    return false;
}
bool InvoiceBST::remove(const string& invoiceID) {
    Node** current = &root;
    while (*current != nullptr &&
           (*current)->data.invoiceID != invoiceID) {

        if (invoiceID < (*current)->data.invoiceID) {
            current = &((*current)->left);
        }
        else {
            current = &((*current)->right);
        }
    }
    if (*current == nullptr) {
        return false;
    }

    Node* nodeToDelete = *current;
    if (nodeToDelete->left == nullptr &&
        nodeToDelete->right == nullptr) {

        *current = nullptr;
    }
    else if (nodeToDelete->left == nullptr) {
        *current = nodeToDelete->right;
    }
    else if (nodeToDelete->right == nullptr) {
        *current = nodeToDelete->left;
    }
    else {
        Node** successor = &(nodeToDelete->right);

        while ((*successor)->left != nullptr) {
            successor = &((*successor)->left);
        }

        std::swap(nodeToDelete->data, (*successor)->data);

        Node* successorNode = *successor;
        *successor = successorNode->right;

        delete successorNode;
        count--;
        return true;
    }

    delete nodeToDelete;
    count--;
    return true;
}
void InvoiceBST::inorder() const {
    if (root == nullptr) {
        std::cout << "No invoices.\n";
        return;
    }

    printInvoiceTableHeader();
    inorderRec(root);
}
void InvoiceBST::preorder() const {
    if (root == nullptr) {
        std::cout << "No invoices.\n";
        return;
    }

    printInvoiceTableHeader();
    preorderRec(root);
}
void InvoiceBST::postorder() const {
    if (root == nullptr) {
        std::cout << "No invoices.\n";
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
void InvoiceBST::toArrayRec(
    Node* node,
    Invoice arr[],
    int capacity,
    int& index
) const {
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

