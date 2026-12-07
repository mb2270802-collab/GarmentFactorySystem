#ifndef STACK_H
#define STACK_H

#include "models.h"

struct Stack {
public:
    Stack();
    ~Stack();

    void push(const Invoice& inv, int pendingPosition = -1);
    bool pop(Invoice& out);
    bool pop(Invoice& out, int& pendingPosition);
    bool peek(Invoice& out) const;
    bool isEmpty() const;
    int size() const;

    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

private:
    struct Node {
        Invoice data;
        int pendingPosition;
        Node* next;
    };

    Node* topNode;
    int count;
};

#endif
