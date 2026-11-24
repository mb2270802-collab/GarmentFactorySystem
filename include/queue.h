// =====================================================================
//  queue.h  -  Manual Queue (FIFO) of PENDING invoice IDs
//  OWNER: Mohamed Adel (Queue)       Branch: feature/queue
//
//  Stores ONLY invoiceID strings (never full invoices) so invoice data
//  lives in one place (the BST). The oldest pending invoice is served
//  first by processPendingInvoice().
//
//  RULES FOR THE OWNER:
//   - The PUBLIC section is frozen. You own the PRIVATE section.
//   - You MAY switch the private section to a circular array if you
//     prefer; it must GROW when full (enqueue() returns void, so it
//     cannot report "full"). Add a test that wraps around the end of
//     the array and one that grows past the initial capacity.
//   - No std::queue / std::deque / std::list / std::vector.
//
//  Required complexity: enqueue, dequeue, front, isEmpty, size -> O(1)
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
