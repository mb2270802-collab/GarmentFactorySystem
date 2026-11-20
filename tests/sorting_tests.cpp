// sorting_tests.cpp  -  OWNER: Wadaa Mahmoud (Merge Sort)
// Skeleton created by Team Leader. Replace each TODO with real CHECKs.
// Case IDs match tests/TEST_CASES.md (record the actual result there).
// Compile command: see tests/README.md
#include "test_utils.h"
#include "../include/sorting.h"

int main() {
    std::cout << "=== sorting_tests ===\n";

    // TODO SO-01 [Empty] mergeSortByRemaining(arr, 0)
    //      expected: no crash, nothing changes
    // TODO SO-02 [Single] one invoice
    //      expected: unchanged
    // TODO SO-03 [Normal] balances 500, 9000, 1200, 0, 3000
    //      expected: 9000, 3000, 1200, 500, 0 (largest first)
    // TODO SO-04 [Boundary] already sorted descending
    //      expected: unchanged
    // TODO SO-05 [Boundary] sorted ascending
    //      expected: fully reversed to descending
    // TODO SO-06 [Normal] ties: INV-001=700, INV-002=700, INV-003=900
    //      expected: INV-003, INV-001, INV-002 (stable: ties keep ID order)
    // TODO SO-07 [Boundary] odd count (5) and even count (6)
    //      expected: both correctly sorted

    return testSummary();
}
