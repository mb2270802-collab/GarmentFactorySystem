// =====================================================================
//  stack.h  -  Manual Stack of Invoice snapshots (LIFO) used for UNDO
//  OWNER: Wadaa Mahmoud (Stack)      Branch: feature/stack-sorting
//
//  Before InvoiceManager edits an invoice, it pushes a FULL COPY of the
//  old invoice here. undoLastCorrection() pops the newest copy back.
//
//  RULES FOR THE OWNER:
//   - The PUBLIC section is frozen. Do not change names/params/returns.
//   - You own the PRIVATE section: linked nodes (default below) or a
//     dynamic array (new[]/delete[]) are both allowed by the PDF.
//   - No std::stack / std::vector / std::list.
//   - The stack stores FULL Invoice copies, never pointers.
//   - If you choose an array: a dynamic array must GROW when full
//     (allocate bigger, copy, delete[] old). A fixed array is not allowed
//     here because push() returns void and cannot report "full".
//     Either way, add a test that pushes past the initial capacity.
//
//  Required complexity: push, pop, peek, isEmpty, size -> O(1)
// =====================================================================
#ifndef STACK_H
#define STACK_H

#include "models.h"

struct Stack {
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
