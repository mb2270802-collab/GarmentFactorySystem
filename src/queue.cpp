#include "../include/queue.h"

Queue::Queue() : head(nullptr), tail(nullptr), count(0) {}

Queue::~Queue() {
    while (head != nullptr) {
        Node* next = head->next;
        delete head;
        head = next;
    }
    tail = nullptr;
    count = 0;
}

void Queue::enqueue(const string& invoiceID) {
    Node* node = new Node;
    node->invoiceID = invoiceID;
    node->next = nullptr;

    if (tail == nullptr) {
        head = node;
        tail = node;
    } else {
        tail->next = node;
        tail = node;
    }
    count++;
}

bool Queue::dequeue(string& out) {
    if (head == nullptr) {
        return false;
    }
    Node* old = head;
    out = old->invoiceID;
    head = old->next;
    if (head == nullptr) {
        tail = nullptr;
    }
    delete old;
    count--;
    return true;
}

bool Queue::front(string& out) const {
    if (head == nullptr) {
        return false;
    }
    out = head->invoiceID;
    return true;
}

bool Queue::isEmpty() const {
    return count == 0;
}

int Queue::size() const {
    return count;
}
