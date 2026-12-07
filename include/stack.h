#ifndef STACK_H
#define STACK_H

#include "models.h"

class InvoiceManager;

struct Stack {
public:
    Stack();
    ~Stack();

    void push(const Invoice& inv);
    bool pop(Invoice& out);
    bool peek(Invoice& out) const;
    bool isEmpty() const;
    int size() const;

    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

private:
    friend class InvoiceManager;

    struct Node {
        Invoice data;
        int pendingPosition;
        Node* next;
    };

    Node* topNode;
    int count;

    void pushWithPosition(const Invoice& inv, int pendingPosition);
    bool popWithPosition(Invoice& out, int& pendingPosition);
    bool peekWithPosition(Invoice& out, int& pendingPosition) const;
};

#endif
