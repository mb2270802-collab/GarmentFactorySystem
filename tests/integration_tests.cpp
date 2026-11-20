// integration_tests.cpp  -  OWNER: Mostafa Mohamed (InvoiceManager Part A: invoices, validation, Undo)
// Skeleton created by Team Leader. Replace each TODO with real CHECKs.
// Case IDs match tests/TEST_CASES.md (record the actual result there).
// Compile command: see tests/README.md
#include "test_utils.h"
#include "../include/invoice_manager.h"

int main() {
    std::cout << "=== integration_tests ===\n";

    // TODO IM-01 [Invalid] add with total = -100
    //      expected: rejected; nothing stored; message explains
    // TODO IM-02 [Invalid] add with paid = -1
    //      expected: rejected
    // TODO IM-03 [Invalid] add with paid 6000 > total 5000
    //      expected: rejected
    // TODO IM-04 [Invalid] add INV-001 twice
    //      expected: second rejected (duplicate ID)
    // TODO IM-05 [Invalid] add IDs INV-1, INV-0001, ABC-001, INV-01A
    //      expected: all rejected (format INV- + 3 digits)
    // TODO IM-06 [Invalid] add PURCHASE with partyID SUP-99 (not registered)
    //      expected: rejected
    // TODO IM-07 [Invalid] add with date 2026/11/20 or empty
    //      expected: rejected
    // TODO IM-08 [Normal] add total 12000, paid 5000, remaining typed as 1
    //      expected: stored remaining = 7000 (input remaining ignored)
    // TODO IM-09 [Normal] add unpaid INV-001 and fully paid INV-002
    //      expected: INV-001 pending, INV-002 not pending
    // TODO IM-10 [Invalid] edit INV-001 with identical values
    //      expected: rejected 'No changes'; undo stack size unchanged
    // TODO IM-11 [Normal] edit INV-001 total 12000 -> 15000; undo
    //      expected: after undo total 12000, remaining 7000 again
    // TODO IM-12 [Integration] edit INV-001 paid -> 12000 (Paid); then undo
    //      expected: edit: leaves queue; undo: unpaid again and back in queue (rear)
    // TODO IM-13 [Invalid] delete an invoice with remaining > 0
    //      expected: rejected (outstanding balance); nothing changed
    // TODO IM-14 [Normal] delete a Paid invoice
    //      expected: true; findInvoice returns empty ID; not in queue
    // TODO IM-15 [Integration] delete Paid INV-002; undo
    //      expected: INV-002 restored with the same values
    // TODO IM-16 [Invalid] delete INV-999 (missing)
    //      expected: rejected; undo stack size unchanged
    // TODO IM-17 [Empty] delete / undo / process on an empty system
    //      expected: all return false with clear messages
    // TODO IM-28 [Empty] undo with nothing to undo
    //      expected: false 'Nothing to undo'
    // TODO IM-36 [Invalid] edit (correction) paidAmount 13000 on total 12000, and paidAmount -1
    //      expected: both rejected; BST, Queue order, undo stack size unchanged (D5)
    // TODO IM-37 [Normal] edit (correction) paidAmount 5000 -> 8000 on total 12000
    //      expected: remaining 4000; one undo record; lastReceipt UNCHANGED (not a payment) (D5)
    // TODO IM-38 [Integration] edit (correction) a Paid invoice: paidAmount 12000 -> 10000
    //      expected: unpaid again; enters the queue at the REAR; undo makes it Paid and removes it (D5, D3)

    return testSummary();
}
