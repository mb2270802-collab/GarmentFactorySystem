#ifndef STACK_H
#define STACK_H

#include "models.h"

struct Stack {
private:
    struct Node {
        Invoice data;
        Node*   next;
    };
    Node* topNode;
    int   count;

    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

public:
    Stack();
    ~Stack();

    void push(const Invoice& inv);

    bool pop(Invoice& out);

    bool peek(Invoice& out) const;

    bool isEmpty() const;

    int size() const;
};

#endif
