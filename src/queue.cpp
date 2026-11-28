// queue.cpp  -  STUB created by Team Leader so the project compiles.
// TODO(Mohamed - Queue): replace every function body with the real
// implementation. Keep the signatures exactly as in queue.h.
#include "../include/queue.h"

Queue::Queue() : head(nullptr), tail(nullptr), count(0) {}

Queue::~Queue() {
    while (head != nullptr) {    // walk from the front to the back
        Node* next = head->next; // save next BEFORE deleting the node
        delete head;             // free the current node
        head = next;             // move on
    }
    tail = nullptr;              // no nodes left
    count = 0;
}

void Queue::enqueue(const string& invoiceID) {
    Node* node = new Node;       // create the new node
    node->invoiceID = invoiceID; // store the ID
    node->next = nullptr;        // it will be the last node

    if (tail == nullptr) {       // queue was empty: node is head AND tail
        head = node;
        tail = node;
    } else {                     // otherwise link it after the old tail
        tail->next = node;
        tail = node;
    }
    count++;
}

bool Queue::dequeue(string& out) {
    if (head == nullptr) {       // empty queue: nothing to remove
        return false;            // 'out' is NOT touched
    }
    Node* old = head;            // remember the node we will delete
    out = old->invoiceID;        // copy the oldest ID to the caller
    head = old->next;            // move head to the next node (save next BEFORE delete)
    if (head == nullptr) {       // that was the last element
        tail = nullptr;          // reset tail too, or it would dangle
    }
    delete old;                  // free the removed node
    count--;
    return true;
}

bool Queue::front(string& out) const {
    if (head == nullptr) {       // empty queue: nothing to copy
        return false;            // 'out' is NOT touched
    }
    out = head->invoiceID;       // copy the oldest ID, do not remove it
    return true;
}

bool Queue::isEmpty() const {
    return count == 0;   // empty exactly when no IDs are waiting
}

int Queue::size() const {
    return count;        // count is updated by enqueue/dequeue
}
