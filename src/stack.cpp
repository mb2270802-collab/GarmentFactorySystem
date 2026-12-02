#include "../include/stack.h"

Stack::Stack() : topNode(nullptr), count(0) {}

Stack::~Stack() {
    while (topNode != nullptr) {
        Node* next = topNode->next;
        delete topNode;
        topNode = next;
    }
    count = 0;
}

void Stack::push(const Invoice& inv) {
    topNode = new Node{inv, topNode};
    ++count;
}

bool Stack::pop(Invoice& out) {
    if (topNode == nullptr) return false;
    Node* old = topNode;
    out = old->data;
    topNode = old->next;
    delete old;
    --count;
    return true;
}

bool Stack::peek(Invoice& out) const {
    if (topNode == nullptr) return false;
    out = topNode->data;
    return true;
}

bool Stack::isEmpty() const { return topNode == nullptr; }

int Stack::size() const { return count; }
