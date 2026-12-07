#ifndef QUEUE_H
#define QUEUE_H

#include "models.h"

class InvoiceManager;

struct Queue {
public:
    Queue();
    ~Queue();

    void enqueue(const std::string& invoiceID);
    bool dequeue(std::string& out);
    bool front(std::string& out) const;
    bool isEmpty() const;
    int size() const;

    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

private:
    friend class InvoiceManager;

    struct Node {
        std::string invoiceID;
        Node* next;
    };

    Node* head;
    Node* tail;
    int count;

    void enqueueAt(const std::string& invoiceID, int position);
};

#endif
