// =====================================================================
//  stack.h - Manual Stack of Invoice snapshots (LIFO) used for UNDO
//  OWNER: Wadaa Mahmoud (Stack)
//  IMPLEMENTATION: Manually implemented linked-node Stack
//
//  Before InvoiceManager edits an invoice, it pushes a FULL COPY of the
//  old invoice here. undoLastCorrection() pops the newest copy back.
//
//  TEAM RULES:
//   - Follow A10: all manually implemented Data Structures use struct
//     instead of class, while preserving explicit public/private sections.
//   - The team-approved class-to-struct convention change is allowed.
//   - Do not change public API names, parameters, or return types
//     without team approval.
//   - Keep internal nodes and pointers private.
//   - Use a manually implemented linked structure (not a dynamic array).
//   - No std::stack / std::vector / std::list.
//   - The stack stores FULL Invoice copies, never pointers.
//
//  Required complexity: push, pop, peek, isEmpty, size -> O(1)
// =====================================================================
#ifndef STACK_H
#define STACK_H

#include "models.h"

class Stack {
public:
    Stack();                       // creates an empty stack
    ~Stack();                      // frees every node (no memory leaks)

    // Puts a copy of inv on the top of the stack.
    void push(const Invoice& inv);

    // Removes the top invoice and copies it into 'out'.
    // Returns false (and leaves 'out' unchanged) if the stack is empty.
    bool pop(Invoice& out);

    // Copies the top invoice into 'out' WITHOUT removing it.
    // Returns false if the stack is empty.
    bool peek(Invoice& out) const;

    // True if the stack has no elements.
    bool isEmpty() const;

    // Number of invoices currently stored.
    int size() const;

    // Copying a stack is disabled (it owns raw pointers).
    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

private:
    struct Node {
        Invoice data;
        Node*   next;              // node below this one
    };
    Node* topNode;                 // nullptr when empty
    int   count;
};

#endif // STACK_H
