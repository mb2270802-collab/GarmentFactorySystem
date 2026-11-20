// stack_tests.cpp  -  OWNER: Wadaa Mahmoud (Stack)
// Skeleton created by Team Leader. Replace each TODO with real CHECKs.
// Case IDs match tests/TEST_CASES.md (record the actual result there).
// Compile command: see tests/README.md
#include "test_utils.h"
#include "../include/stack.h"

int main() {
    std::cout << "=== stack_tests ===\n";

    // TODO ST-01 [Empty] pop() on a new stack
    //      expected: returns false, out unchanged, no crash
    // TODO ST-02 [Empty] peek() on a new stack
    //      expected: returns false, no crash
    // TODO ST-03 [Single] push A; peek; pop
    //      expected: peek gives A and size stays 1; pop gives A; then isEmpty()==true, size()==0
    // TODO ST-04 [Normal] push A, B, C; pop x3
    //      expected: pops C, B, A (LIFO); size 3,2,1,0
    // TODO ST-05 [Normal] push X; change the original X; pop
    //      expected: popped copy has the OLD values (full independent copy)
    // TODO ST-06 [Boundary] (array version only) push more items than the initial capacity
    //      expected: all pushes kept, popped in LIFO order

    return testSummary();
}
