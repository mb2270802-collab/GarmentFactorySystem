// queue.cpp  -  STUB created by Team Leader so the project compiles.
// TODO(Mohamed - Queue): replace every function body with the real
// implementation. Keep the signatures exactly as in queue.h.
#include "../include/queue.h"

Queue::Queue() : head(nullptr), tail(nullptr), count(0) {}

Queue::~Queue() {
    // TODO: delete all nodes
    head = tail = nullptr;
    count = 0;
}

void Queue::enqueue(const string& invoiceID) {
    (void)invoiceID; // TODO: add at tail
}

bool Queue::dequeue(string& out) {
    (void)out; // TODO: remove from head
    return false;
}

bool Queue::front(string& out) const {
    (void)out; // TODO
    return false;
}

bool Queue::isEmpty() const { return true; }  // TODO

int Queue::size() const { return 0; }         // TODO
