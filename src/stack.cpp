// stack.cpp  -  STUB created by Team Leader so the project compiles.
// TODO(Wadaa - Stack): replace every function body with the real
// linked-node implementation. Keep the signatures exactly as in stack.h.
#include "../include/stack.h"

Stack::Stack() : topNode(nullptr), count(0) {}

Stack::~Stack() {
    // TODO: delete all nodes
    topNode = nullptr;
    count = 0;
}

void Stack::push(const Invoice& inv) {
    (void)inv; // TODO: create a node and put it on top
}

bool Stack::pop(Invoice& out) {
    (void)out; // TODO
    return false;
}

bool Stack::peek(Invoice& out) const {
    (void)out; // TODO
    return false;
}

bool Stack::isEmpty() const { return true; }  // TODO

int Stack::size() const { return 0; }         // TODO
