#include "../include/stack.h"

Stack::Stack() : topNode(nullptr), count(0) {}

Stack::~Stack() {
    while (topNode != nullptr) {
        Node* next = topNode->next;
        delete topNode;
        topNode = next;
    }
}

void Stack::push(const Invoice& inv, int pendingPosition) {
    topNode = new Node{inv, pendingPosition, topNode};
    ++count;
}

bool Stack::pop(Invoice& out) {
    int pendingPosition;
    return pop(out, pendingPosition);
}

bool Stack::pop(Invoice& out, int& pendingPosition) {
    if (topNode == nullptr) {
        return false;
    }

    Node* top = topNode;
    out = top->data;
    pendingPosition = top->pendingPosition;
    topNode = top->next;
    delete top;
    --count;
    return true;
}

bool Stack::peek(Invoice& out) const {
    if (topNode == nullptr) {
        return false;
    }

    out = topNode->data;
    return true;
}

bool Stack::isEmpty() const {
    return topNode == nullptr;
}

int Stack::size() const {
    return count;
}
