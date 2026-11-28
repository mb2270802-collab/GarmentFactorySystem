#include "../include/bst.h"

// Constructor
InvoiceBST::InvoiceBST() : root(nullptr), count(0) {}

// Destructor
InvoiceBST::~InvoiceBST() {
    destroy(root);
    root = nullptr;
    count = 0;
}

// Insert
bool InvoiceBST::insert(const Invoice& inv) {
    std::cout << "DEBUG INSERT: ID = " << inv.invoiceID << std::endl;
    std::cout << "DEBUG INSERT: root = " << root << std::endl;

    Node* newNode = new Node;
    newNode->data = inv;
    newNode->left = nullptr;
    newNode->right = nullptr;

    if (root == nullptr) {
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
            std::cout << "DEBUG: DUPLICATE FOUND!" << std::endl;
            delete newNode;
            return false;
        }
    }

    if (inv.invoiceID < parent->data.invoiceID) {
        parent->left = newNode;
    }
    else {
        parent->right = newNode;
    }

    count++;
    return true;
}

// Search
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

// Remove
bool InvoiceBST::remove(const string& invoiceID) {
    Node** current = &root;

    // Find the node
    while (*current != nullptr &&
           (*current)->data.invoiceID != invoiceID) {

        if (invoiceID < (*current)->data.invoiceID) {
            current = &((*current)->left);
        }
        else {
            current = &((*current)->right);
        }
    }

    // ID not found
    if (*current == nullptr) {
        return false;
    }

    Node* nodeToDelete = *current;

    // Case 1: No children (leaf)
    if (nodeToDelete->left == nullptr &&
        nodeToDelete->right == nullptr) {

        *current = nullptr;
    }

    // Case 2: Only right child
    else if (nodeToDelete->left == nullptr) {
        *current = nodeToDelete->right;
    }

    // Case 2: Only left child
    else if (nodeToDelete->right == nullptr) {
        *current = nodeToDelete->left;
    }

    // Case 3: Two children
    else {
        Node** successor = &(nodeToDelete->right);

        while ((*successor)->left != nullptr) {
            successor = &((*successor)->left);
        }

        nodeToDelete->data = (*successor)->data;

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

// Inorder traversal
void InvoiceBST::inorder() const {
    if (root == nullptr) {
        std::cout << "No invoices.\n";
        return;
    }

    printInvoiceTableHeader();
    inorderRec(root);
}

// Preorder traversal
void InvoiceBST::preorder() const {
    if (root == nullptr) {
        std::cout << "No invoices.\n";
        return;
    }

    printInvoiceTableHeader();
    preorderRec(root);
}

// Postorder traversal
void InvoiceBST::postorder() const {
    if (root == nullptr) {
        std::cout << "No invoices.\n";
        return;
    }

    printInvoiceTableHeader();
    postorderRec(root);
}

// Size
int InvoiceBST::size() const {
    return count;
}

// Copy tree into array
int InvoiceBST::toArray(Invoice arr[], int capacity) const {
    if (capacity <= 0 || arr == nullptr) {
        return 0;
    }

    int index = 0;
    toArrayRec(root, arr, capacity, index);

    return index;
}

// Destroy tree
void InvoiceBST::destroy(Node* node) {
    if (node == nullptr) {
        return;
    }

    destroy(node->left);
    destroy(node->right);

    delete node;
}

// Inorder: Left - Root - Right
void InvoiceBST::inorderRec(Node* node) const {
    if (node == nullptr) {
        return;
    }

    inorderRec(node->left);
    printInvoiceRow(node->data);
    inorderRec(node->right);
}

// Preorder: Root - Left - Right
void InvoiceBST::preorderRec(Node* node) const {
    if (node == nullptr) {
        return;
    }

    printInvoiceRow(node->data);
    preorderRec(node->left);
    preorderRec(node->right);
}

// Postorder: Left - Right - Root
void InvoiceBST::postorderRec(Node* node) const {
    if (node == nullptr) {
        return;
    }

    postorderRec(node->left);
    postorderRec(node->right);
    printInvoiceRow(node->data);
}

// Copy invoices in inorder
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

