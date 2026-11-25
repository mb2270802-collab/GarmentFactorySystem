// =====================================================================
//  queue.h  -  Manual Queue (FIFO) of PENDING invoice IDs
//  OWNER: Mohamed Adel (Queue)       Branch: feature/queue
//
//  Stores ONLY invoiceID strings (never full invoices) so invoice data
//  lives in one place (the BST). The oldest pending invoice is served
//  first by processPendingInvoice().
//
//  IMPLEMENTATION NOTES:
//   - The Queue uses a manually implemented linked structure.
//   - Keep internal nodes and pointers private.
//   - Do not change public API declarations without team approval.
//   - The team-approved class-to-struct convention is allowed.
//   - Do not use std::queue / std::deque / std::list / std::vector.
//   - Preserve FIFO behavior and the required O(1) complexity.
// =====================================================================
#ifndef QUEUE_H
#define QUEUE_H

#include "models.h"

struct Queue {
public:
    Queue();                       // creates an empty queue
    ~Queue();                      // frees every node

    // Adds invoiceID at the BACK of the queue.
    void enqueue(const string& invoiceID);

    // Removes the FRONT (oldest) ID and copies it into 'out'.
    // Returns false (and leaves 'out' unchanged) if the queue is empty.
    bool dequeue(string& out);

    // Copies the FRONT ID into 'out' WITHOUT removing it.
    // Returns false if the queue is empty.
    bool front(string& out) const;

    // True if the queue has no elements.
    bool isEmpty() const;

    // Number of IDs currently waiting.
    int size() const;

    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

private:
    struct Node {
        string invoiceID;
        Node*  next;
    };
    Node* head;                    // front (dequeue side), nullptr when empty
    Node* tail;                    // back  (enqueue side), nullptr when empty
    int   count;
};

#endif // QUEUE_H
