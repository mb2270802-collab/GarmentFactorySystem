#include "../include/queue.h"

Queue::Queue() : head(nullptr), tail(nullptr), count(0) {}

Queue::~Queue() {
    while (head != nullptr) {
        Node* next = head->next;
        delete head;
        head = next;
    }
}

void Queue::enqueue(const std::string& invoiceID) {
    Node* node = new Node{invoiceID, nullptr};

    if (tail == nullptr) {
        head = node;
    } else {
        tail->next = node;
    }

    tail = node;

    count++;
}

void Queue::enqueueAt(const std::string& invoiceID, int position) {
    if (position <= 0) {
        Node* node = new Node{invoiceID, head};
        head = node;

        if (tail == nullptr) {
            tail = node;
        }

        ++count;
        return;
    }

    if (position >= count) {
        enqueue(invoiceID);
        return;
    }

    Node* previous = head;
    for (int i = 1; i < position; ++i) {
        previous = previous->next;
    }

    Node* node = new Node{invoiceID, previous->next};
    previous->next = node;
    ++count;
}

bool Queue::dequeue(std::string& out) {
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

bool Queue::front(std::string& out) const {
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
