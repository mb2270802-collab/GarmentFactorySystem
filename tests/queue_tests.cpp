// queue_tests.cpp  -  OWNER: Mohamed Adel (Queue)
// Skeleton created by Team Leader. Replace each TODO with real CHECKs.
// Case IDs match tests/TEST_CASES.md (record the actual result there).
// Compile command: see tests/README.md
#include "test_utils.h"
#include "../include/queue.h"

int main() {
    std::cout << "=== queue_tests ===\n";

    // TODO QU-01 [Empty] dequeue() on a new queue
    //      expected: returns false, no crash
    // TODO QU-02 [Empty] front() on a new queue
    //      expected: returns false, no crash
    // TODO QU-03 [Single] enqueue A; front; dequeue
    //      expected: front gives A (size 1); dequeue gives A; then isEmpty()==true
    // TODO QU-04 [Normal] enqueue A, B, C; dequeue x3
    //      expected: dequeues A, B, C (FIFO)
    // TODO QU-05 [Boundary] enqueue A; dequeue; enqueue B; front
    //      expected: front is B (head/tail reset correctly after becoming empty)
    // TODO QU-06 [Normal] enqueue A,B,C; repeat size() times: dequeue then enqueue
    //      expected: order still A, B, C; size still 3
    // TODO QU-07 [Boundary] (array version only) wrap around the end and grow past capacity
    //      expected: FIFO order kept

    return testSummary();
}
