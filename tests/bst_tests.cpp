// bst_tests.cpp  -  OWNER: Mohra Adel (InvoiceBST)
// Skeleton created by Team Leader. Replace each TODO with real CHECKs.
// Case IDs match tests/TEST_CASES.md (record the actual result there).
// Compile command: see tests/README.md
#include "test_utils.h"
#include "../include/bst.h"

int main() {
    std::cout << "=== bst_tests ===\n";

    // TODO BS-01 [Empty/Invalid] search INV-999 on empty tree, then on a tree with 3 invoices
    //      expected: false both times
    // TODO BS-02 [Invalid] insert INV-001 twice
    //      expected: second insert false; size stays 1
    // TODO BS-03 [Single] root-only tree: insert INV-001; remove INV-001
    //      expected: remove true; size 0; search false
    // TODO BS-04 [Boundary] remove a LEAF
    //      expected: true; others still found; inorder still sorted
    // TODO BS-05 [Boundary] remove a node with ONE child
    //      expected: true; its child still found
    // TODO BS-06 [Boundary] remove a node with TWO children
    //      expected: true; replaced by inorder successor; inorder sorted
    // TODO BS-07 [Boundary] remove the ROOT of a 5-node tree
    //      expected: true; all 4 others found
    // TODO BS-08 [Normal] insert INV-003, INV-001, INV-002; toArray
    //      expected: array order INV-001, INV-002, INV-003 (inorder sorted)
    // TODO BS-09 [Boundary] toArray with capacity smaller than size()
    //      expected: copies exactly 'capacity' items, no overflow
    // TODO BS-10 [Normal] insert INV-002, INV-001, INV-003; print traversals
    //      expected: inorder 001,002,003; preorder 002,001,003; postorder 001,003,002
    // TODO BS-11 [Boundary] insert INV-001..INV-010 in order (chain)
    //      expected: all 10 found; documents the O(n) limitation

    return testSummary();
}
