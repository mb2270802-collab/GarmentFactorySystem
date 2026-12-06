# Test Cases (official testing table: input, expected, actual, outcome)

Every case has an ID that also appears in the CHECK names of its test file.
**Actual result** and **Outcome** record the final run of the seven test programs (6 Dec 2026, g++ 13.3.0,
`-std=c++11 -Wall -Wextra -pedantic -Werror`): 89 automated test cases, 219 CHECKs, 219 passed, 0 failed.
Categories follow the official guide, section 09: Normal, Empty, Boundary & single item, Invalid data, Integration, Algorithm.

## How to run tests

Run these commands from the project folder. Each test file is compiled on its own. The two
InvoiceManager test files need all the `src` files except `main.cpp`.

```bash
g++ -std=c++11 -Wall -Wextra -pedantic -Werror tests/stack_tests.cpp src/stack.cpp -o stack_tests
g++ -std=c++11 -Wall -Wextra -pedantic -Werror tests/sorting_tests.cpp src/sorting.cpp -o sorting_tests
g++ -std=c++11 -Wall -Wextra -pedantic -Werror tests/queue_tests.cpp src/queue.cpp -o queue_tests
g++ -std=c++11 -Wall -Wextra -pedantic -Werror tests/linkedlist_tests.cpp src/linkedlist.cpp -o linkedlist_tests
g++ -std=c++11 -Wall -Wextra -pedantic -Werror tests/bst_tests.cpp src/bst.cpp -o bst_tests
g++ -std=c++11 -Wall -Wextra -pedantic -Werror tests/integration_tests.cpp src/invoice_manager.cpp src/invoice_manager_services.cpp src/sorting.cpp src/stack.cpp src/queue.cpp src/linkedlist.cpp src/bst.cpp -o integration_tests
g++ -std=c++11 -Wall -Wextra -pedantic -Werror tests/manager_services_tests.cpp src/invoice_manager.cpp src/invoice_manager_services.cpp src/sorting.cpp src/stack.cpp src/queue.cpp src/linkedlist.cpp src/bst.cpp -o manager_services_tests
```

Then run each program, for example `./stack_tests` on Linux or `stack_tests.exe` on Windows. Each
program prints one line per CHECK and ends with `N passed, 0 failed.` when every check passes.

| Test program | Cases | CHECKs |
|---|---|---|
| `stack_tests` | 6 | 15 |
| `sorting_tests` | 8 | 10 |
| `queue_tests` | 7 | 15 |
| `linkedlist_tests` | 10 | 19 |
| `bst_tests` | 14 | 31 |
| `integration_tests` | 24 | 67 |
| `manager_services_tests` | 20 | 62 |
| **Total** | **89** | **219** |

## Ownership of the IM cases

Every IM case belongs to exactly one file (44 in total). The IM numbers are kept from earlier versions
of the suite, so some numbers are not used.

| File | Owner | IM cases |
|---|---|---|
| `tests/integration_tests.cpp` | Mostafa Mohamed (Part A) | IM-01…IM-10, IM-13…IM-16, IM-28, IM-36…IM-38, IM-42, IM-43, IM-49…IM-51, IM-56 (24 cases) |
| `tests/manager_services_tests.cpp` | Hala Mohamed (Part B) | IM-18, IM-19, IM-21, IM-22, IM-24, IM-26, IM-27, IM-29…IM-35, IM-45, IM-46, IM-48, IM-52, IM-54, IM-55 (20 cases) |

Part A cases use `getLastReceipt` (IM-37) from Part B, and Part B cases use `addInvoice`, `editInvoice`
and `undoLastCorrection` from Part A, so these cases pass only when both parts work.

### Stack — Wadaa Mahmoud (tests/stack_tests.cpp)

| ID | Category | Input / steps | Expected result | Actual result | Outcome |
|---|---|---|---|---|---|
| ST-01 | Empty | pop() on a new stack | returns false, out unchanged, stack still empty | 2/2 CHECKs passed | PASS |
| ST-02 | Empty | peek() on a new stack | returns false, out unchanged | 1/1 CHECKs passed | PASS |
| ST-03 | Single | push A; peek; pop | peek gives A and size stays 1; pop gives A; stack empty | 3/3 CHECKs passed | PASS |
| ST-04 | Normal | push A, B, C; pop three times | pops C, B, A (LIFO); size 3, 2, 1, 0 | 4/4 CHECKs passed | PASS |
| ST-05 | Normal | push X; change the original X; peek | stored copy keeps the OLD values (independent copy) | 1/1 CHECKs passed | PASS |
| ST-06 | Boundary | push 999; pop 500; push 201 more; pop all; one extra pop | sizes 999, 499, 700; every pop in exact LIFO order with all fields; empty at the end; extra pop fails | 4/4 CHECKs passed | PASS |

### Queue — Mohamed Adel (tests/queue_tests.cpp)

| ID | Category | Input / steps | Expected result | Actual result | Outcome |
|---|---|---|---|---|---|
| QU-01 | Empty | dequeue() on a new queue | returns false, out unchanged, queue still empty | 2/2 CHECKs passed | PASS |
| QU-02 | Empty | front() on a new queue | returns false, out unchanged | 1/1 CHECKs passed | PASS |
| QU-03 | Single | enqueue A; front; dequeue | front gives A and size stays 1; dequeue gives A; queue empty | 3/3 CHECKs passed | PASS |
| QU-04 | Normal | enqueue A, B, C; dequeue three times | size 3; dequeues A, B, C (FIFO); then empty | 2/2 CHECKs passed | PASS |
| QU-05 | Boundary | enqueue A; dequeue; enqueue B, C | front is B (tail was reset when the queue became empty); B then C dequeued | 2/2 CHECKs passed | PASS |
| QU-06 | Normal | A, B, C; dequeue and enqueue each item once (full rotation) | size still 3, order still A, B, C | 1/1 CHECKs passed | PASS |
| QU-07 | Boundary | enqueue 999; dequeue 500; enqueue 300 more; dequeue all | sizes 999, 499, 799; every dequeue in exact FIFO order; empty at the end; extra dequeue fails | 4/4 CHECKs passed | PASS |

### Merge Sort — Wadaa Mahmoud (tests/sorting_tests.cpp)

| ID | Category | Input / steps | Expected result | Actual result | Outcome |
|---|---|---|---|---|---|
| SO-01 | Empty | mergeSortByRemaining(arr, 0) | no crash, array unchanged | 1/1 CHECKs passed | PASS |
| SO-02 | Single | one invoice | unchanged | 1/1 CHECKs passed | PASS |
| SO-03 | Normal | balances 500, 9000, 1200, 0, 3000 | 9000, 3000, 1200, 500, 0; IDs move with their balances | 2/2 CHECKs passed | PASS |
| SO-04 | Boundary | already sorted descending | unchanged | 1/1 CHECKs passed | PASS |
| SO-05 | Boundary | sorted ascending | reversed to descending; IDs move with their balances | 1/1 CHECKs passed | PASS |
| SO-06 | Algorithm | INV-001 = 700, INV-002 = 700, INV-003 = 900 | INV-003, INV-001, INV-002 (stable: ties keep ID order) | 1/1 CHECKs passed | PASS |
| SO-07 | Boundary | even count: 2, 7, 1, 8, 2, 8 | 8, 8, 7, 2, 2, 1, stable | 1/1 CHECKs passed | PASS |
| SO-08 | Algorithm | 999 invoices, pseudo-random balances (seed 12345, 50 distinct values, many ties) | descending and stable; every ID exactly once; total balance unchanged | 2/2 CHECKs passed | PASS |

### Singly Linked List (SupplierList) — Dmianah Amgad (tests/linkedlist_tests.cpp)

| ID | Category | Input / steps | Expected result | Actual result | Outcome |
|---|---|---|---|---|---|
| LL-01 | Empty | new list: isEmpty, size, search, remove, display | empty, size 0; search and remove return false; display prints `No suppliers.` | 4/4 CHECKs passed | PASS |
| LL-02 | Normal | insert SUP-01; search SUP-01 | insert true, size 1; search returns ID, name and phone | 2/2 CHECKs passed | PASS |
| LL-03 | Invalid | insert another supplier with ID SUP-01 | rejected; size 1; original name kept | 1/1 CHECKs passed | PASS |
| LL-04 | Invalid | search SUP-99 (missing) | false; result unchanged | 1/1 CHECKs passed | PASS |
| LL-05 | Normal | list SUP-01, SUP-02, SUP-03; remove the head SUP-01 | true, size 2; SUP-02 and SUP-03 still found | 2/2 CHECKs passed | PASS |
| LL-06 | Normal | remove the middle SUP-02 | true, size 1; SUP-03 still found | 2/2 CHECKs passed | PASS |
| LL-07 | Boundary | list A, B, C; remove the tail C; insert D | size 2 then 3; display order A, B, D (tail pointer updated) | 3/3 CHECKs passed | PASS |
| LL-08 | Single | remove the only supplier; insert a new one | list empty after remove; new supplier found, size 1 | 2/2 CHECKs passed | PASS |
| LL-09 | Invalid | remove SUP-99 from a non-empty list | false; size and contents unchanged | 1/1 CHECKs passed | PASS |
| LL-10 | Normal | display a list holding SUP-03 | output shows ID, name and phone | 1/1 CHECKs passed | PASS |

### Binary Search Tree (InvoiceBST) — Mohra Adel (tests/bst_tests.cpp)

Tree used in BS-02, BS-05…BS-07, BS-10 and BS-11 (IDs inserted in this order): 050, 030, 070, 020, 040, 080.

| ID | Category | Input / steps | Expected result | Actual result | Outcome |
|---|---|---|---|---|---|
| BS-01 | Empty | search, the three traversals and toArray on an empty tree | size 0; search false, out unchanged; each traversal prints `No invoices.`; toArray returns 0 and writes nothing | 3/3 CHECKs passed | PASS |
| BS-02 | Normal | search INV-040 and INV-045 in the 6-node tree | INV-040 found with every field; INV-045 not found, out unchanged | 2/2 CHECKs passed | PASS |
| BS-03 | Invalid | insert INV-001 twice | second insert false; size 1; original kept | 1/1 CHECKs passed | PASS |
| BS-04 | Single | remove the only node; insert again | tree empty after remove; insert works again, size 1 | 2/2 CHECKs passed | PASS |
| BS-05 | Normal | remove leaf INV-020 | true, size 5; inorder 030, 040, 050, 070, 080 | 2/2 CHECKs passed | PASS |
| BS-06 | Normal | remove INV-070 (one child) | true, size 5; child INV-080 still linked; inorder sorted | 2/2 CHECKs passed | PASS |
| BS-07 | Normal | remove INV-030 (two children) | inorder 020, 040, 050, 070, 080; preorder 050, 040, 020, 070, 080 (replaced by successor INV-040) | 2/2 CHECKs passed | PASS |
| BS-08 | Boundary | tree 050, 030, 070, 020, 080; remove the root INV-050 | size 4; successor INV-070 becomes the root (preorder 070, 030, 020, 080); inorder sorted | 2/2 CHECKs passed | PASS |
| BS-09 | Boundary | tree 050, 030, 070, 060, 080, 065; remove INV-050 (successor INV-060 is deep in the right subtree and has a right child) | size 5; preorder 060, 030, 070, 065, 080; INV-060 keeps its data; inorder sorted | 3/3 CHECKs passed | PASS |
| BS-10 | Invalid | remove INV-999, INV-045 and "" | all false; size 6; preorder unchanged | 2/2 CHECKs passed | PASS |
| BS-11 | Algorithm | inorder, preorder and postorder of the 6-node tree | 020, 030, 040, 050, 070, 080 / 050, 030, 020, 040, 070, 080 / 020, 040, 030, 080, 070, 050 | 3/3 CHECKs passed | PASS |
| BS-12 | Normal | toArray with capacity 3 on a 3-node tree | returns 3; IDs 001, 002, 003 in order; every field copied | 2/2 CHECKs passed | PASS |
| BS-13 | Boundary | toArray with capacity 2 on a 5-node tree; then capacity 0 and -5 | 2 smallest IDs copied, nothing written past capacity; capacity 0 or negative returns 0 | 3/3 CHECKs passed | PASS |
| BS-14 | Boundary | insert INV-001…INV-010 in order | every insert and search works; the tree is a chain (preorder equals inorder) | 2/2 CHECKs passed | PASS |

### InvoiceManager Part A: invoices, validation, Undo — Mostafa Mohamed (tests/integration_tests.cpp)

| ID | Category | Input / steps | Expected result | Actual result | Outcome |
|---|---|---|---|---|---|
| IM-01 | Invalid | add with total -100 | rejected; nothing stored; message explains | 2/2 CHECKs passed | PASS |
| IM-02 | Invalid | add with paid -1 | rejected; nothing stored | 1/1 CHECKs passed | PASS |
| IM-03 | Invalid | add with paid 6000 > total 5000 | rejected; nothing stored | 1/1 CHECKs passed | PASS |
| IM-04 | Invalid | add INV-001 twice | second rejected; first invoice unchanged | 2/2 CHECKs passed | PASS |
| IM-05 | Invalid / Boundary | add INV-1, INV-0001, ABC-001, INV-01A, INV-000, ""; then INV-001 and INV-999 | all malformed IDs and INV-000 rejected and not stored; INV-001 and INV-999 accepted | 2/2 CHECKs passed | PASS |
| IM-06 | Invalid | add PURCHASE for SUP-99 (not registered) | rejected; nothing stored | 1/1 CHECKs passed | PASS |
| IM-07 | Invalid / Boundary | dates 2026/11/20, 2026-02-29, 2026-04-31, 2026-13-01, 2026-01-00, 0000-01-01, 1900-02-29; type RETURN; empty party; dates 2024-02-29, 2000-02-29, 2026-04-30, 2026-12-31, 2026-02-28 | invalid dates, type and party rejected and not stored, with a "valid Gregorian date" message for dates; the five real dates accepted | 16/16 CHECKs passed | PASS |
| IM-08 | Normal | add total 12000, paid 5000, remaining given as 1 | remaining recomputed as 7000; other fields stored as given | 2/2 CHECKs passed | PASS |
| IM-09 | Integration | add unpaid INV-001 and Paid INV-002 | queue holds only INV-001 | 1/1 CHECKs passed | PASS |
| IM-10 | Invalid | one real edit; then an edit with identical values; undo twice | identical edit rejected with a message; the only undo record is the real edit | 3/3 CHECKs passed | PASS |
| IM-13 | Invalid | delete an invoice with balance 7000 | rejected; invoice unchanged; still pending; no undo record | 2/2 CHECKs passed | PASS |
| IM-14 | Normal | delete a Paid invoice | accepted; invoice gone | 1/1 CHECKs passed | PASS |
| IM-15 | Integration | delete a Paid invoice; undo | every field restored; it stays out of the queue | 2/2 CHECKs passed | PASS |
| IM-16 | Invalid | one edit; delete INV-999 (missing); undo twice | delete rejected; undo stack unchanged (only the edit is on it) | 2/2 CHECKs passed | PASS |
| IM-28 | Empty | add one invoice; undo | false with a message (adding is not undoable); invoice untouched | 1/1 CHECKs passed | PASS |
| IM-36 | Invalid | edit paid to 13000 (total 12000) and to -1 | both rejected; invoice and queue order unchanged; no undo record | 3/3 CHECKs passed | PASS |
| IM-37 | Normal | edit paid 5000 -> 8000 on total 12000 | remaining 4000; lastReceipt unchanged (a correction is not a payment); one undo record | 3/3 CHECKs passed | PASS |
| IM-38 | Integration | edit a Paid invoice to paid 10000 (total 12000); undo | unpaid again and enters the queue at the rear; undo makes it Paid and removes it from the queue | 4/4 CHECKs passed | PASS |
| IM-42 | Invalid | SALES INV-001 exists; add PURCHASE INV-001; add PURCHASE INV-002 | PURCHASE INV-001 rejected (IDs are shared by both types); PURCHASE INV-002 for a registered supplier accepted | 2/2 CHECKs passed | PASS |
| IM-43 | Boundary | totals/paid 100.004/0, 100.00/99.996, 100.00/99.99 | 100.004 rounded to 100.00; remaining below 0.005 counts as Paid and is not queued; remaining 0.01 is queued | 4/4 CHECKs passed | PASS |
| IM-49 | Integration | queue 001…004; edit date of unpaid 002; edit 002 to Paid; edit date of Paid 005 | unpaid added at the rear; unpaid edit keeps its place; edit to Paid removes it; Paid edit leaves the queue unchanged | 4/4 CHECKs passed | PASS |
| IM-50 | Integration | three edits (total 2000, 3000, 4000); undo four times | undos restore 3000, 2000, 1000 (newest first); fourth undo has nothing to undo | 3/3 CHECKs passed | PASS |
| IM-51 | Integration | queue A, B, C; edit A; undo | edit keeps A at the front; undo restores every field and puts A at the rear (B, C, A) | 3/3 CHECKs passed | PASS |
| IM-56 | Invalid | delete Paid INV-001; add a new INV-001; undo | undo refused with a message; the new INV-001 is kept | 2/2 CHECKs passed | PASS |

### InvoiceManager Part B: payments, receipts, suppliers, pending view, reports — Hala Mohamed (tests/manager_services_tests.cpp)

Setup A/B used by most cases: INV-001 total 12000, paid 5000 (balance 7000), then INV-002 total 4000, paid 0. Queue: INV-001, INV-002.

| ID | Category | Input / steps | Expected result | Actual result | Outcome |
|---|---|---|---|---|---|
| IM-18 | Empty | nextPendingInvoice and a cash payment with no invoices | empty ID; payment rejected with a message; lastReceipt unchanged | 2/2 CHECKs passed | PASS |
| IM-19 | Invalid | setup A/B; pay 0 (cash) and -50 (electronic) | both rejected; invoice, queue, receipt and undo stack unchanged | 3/3 CHECKs passed | PASS |
| IM-21 | Invalid | setup A/B; electronic 8000 on balance 7000 | rejected; invoice, queue, receipt and undo stack unchanged | 2/2 CHECKs passed | PASS |
| IM-22 | Normal | setup A/B; cash 2000 | paid 7000, balance 5000; receipt applied 2000, change 0; INV-001 moves to the rear; one undo record | 4/4 CHECKs passed | PASS |
| IM-24 | Boundary | setup A/B; electronic 7000 (exact balance) | accepted; invoice Paid; receipt fullyPaid; removed from the queue | 2/2 CHECKs passed | PASS |
| IM-26 | Integration | setup A/B; cash 2000; undo | every field restored; invoice stays at the rear; undo stack empty; lastReceipt unchanged by the undo | 3/3 CHECKs passed | PASS |
| IM-27 | Normal | setup A/B; nextPendingInvoice; cash 1000; nextPendingInvoice | front INV-001, then INV-002 | 2/2 CHECKs passed | PASS |
| IM-29 | Invalid | remove SUP-01 while a PURCHASE invoice uses it | rejected; supplier still registered | 1/1 CHECKs passed | PASS |
| IM-30 | Integration | edit the invoice from SUP-01 to SUP-02; remove SUP-01; undo | removal rejected (the undo copy still uses SUP-01); undo restores SUP-01; one undo record | 3/3 CHECKs passed | PASS |
| IM-31 | Normal | remove an unused supplier, twice; remove another unused supplier while 2 undo copies exist; undo twice | first remove works, second fails; removal with undo copies works; undo order kept (INV-002 first, then INV-001) | 4/4 CHECKs passed | PASS |
| IM-32 | Invalid | add SUP-01; add SUP-01 again; add suppliers with empty ID, name or phone | first accepted; duplicate rejected, original kept; empty fields rejected | 3/3 CHECKs passed | PASS |
| IM-33 | Normal | SALES 12000/5000 and 3000/3000, PURCHASE 4500/1000, cash 500; Report 1 | totals 15000.00 and 4500.00; receivables 6500.00, payables 3500.00; latest undo ID shown; exactly two decimals; no empty-state messages | 5/5 CHECKs passed | PASS |
| IM-34 | Empty | all reports and the pending view with no data | Report 1 shows four empty-state messages; Reports 2 and 3 print `No invoices`; Report 4 prints a message and no rows; pending view prints an empty-queue message | 4/4 CHECKs passed | PASS |
| IM-35 | Algorithm | balances 500, 9000, 1200, 0; Report 4 then Report 2 | Report 4: 002, 003, 001, 004; Report 2 still sorted by ID | 2/2 CHECKs passed | PASS |
| IM-45 | Normal | setup A/B; cash 10000 on A; electronic 1500 on B | cash receipt: received 10000, applied 7000, change 3000, Paid, paid not above total, removed from queue; electronic receipt: applied 1500, change 0, balance 4000 -> 2500 | 5/5 CHECKs passed | PASS |
| IM-46 | Invalid | setup A/B; cash 2000; then pay 0 | rejected; lastReceipt still the earlier one; invoice and queue unchanged; next undo is the cash payment | 3/3 CHECKs passed | PASS |
| IM-48 | Integration | three invoices, cash 300; run every report | invoices, queue, lastReceipt and undo stack unchanged (Report 4 sorts a copy) | 4/4 CHECKs passed | PASS |
| IM-52 | Invalid | setup A/B; cash 2000; pay NaN, +infinity, -infinity | each rejected with `Invalid amount.`; invoices, queue and lastReceipt unchanged; no undo record added | 4/4 CHECKs passed | PASS |
| IM-54 | Invalid | setup A/B; cash 2000; invalid PaymentMethod value | rejected with `Invalid payment method.`; nothing changed; no undo record added | 3/3 CHECKs passed | PASS |
| IM-55 | Boundary | setup A/B; cash 2000; cash payment of DBL_MAX | rejected with `Invalid amount.`; nothing changed; no undo record added | 3/3 CHECKs passed | PASS |

### Console menu — manual tests (src/main.cpp)

Owner: Mostafa Mohamed. First tested by hand on Windows (4 Dec 2026), and checked again on the final
code (6 Dec 2026) by sending the same input to the program.

| ID | Category | Input / steps | Expected result | Actual result | Outcome |
|---|---|---|---|---|---|
| UI-01 | Invalid | main menu input: abc | `Choose a number from 0 to 9.`; asks again; no crash | as expected | PASS |
| UI-02 | Invalid | main menu input: 12 and -1 | each rejected with the same message | as expected | PASS |
| UI-03 | Invalid | main menu input: 99999999999999999999 | rejected; no overflow | as expected | PASS |
| UI-04 | Boundary | end of input (Ctrl+Z then Enter on Windows) at the main menu | prints `Input closed. Goodbye.` and exits | as expected | PASS |
| UI-05 | Invalid | amount prompt: 12abc, then 100 | `Please enter a number, e.g. 1500 or 1500.50`; 100 accepted | as expected | PASS |
| UI-06 | Invalid | payment method: X, then C and 400 | `Choose C or E.`; then payment accepted with a correct receipt | as expected | PASS |
| UI-07 | Normal | delete a Paid invoice, answer n | `Cancelled. Nothing was changed.`; invoice still there | as expected | PASS |
| UI-08 | Normal | open the main menu and the Reports menu | options 1–9 and 0; reports 1–4 and 0 | as expected | PASS |
| UI-09 | Normal | edit: change paid 20 -> 30, answer n | shows `Paid amount : 20.00 -> 30.00`; `Cancelled. Nothing was changed.` | as expected | PASS |
