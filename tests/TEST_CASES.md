# Test Cases (official testing table: input, expected, actual, outcome)

Every case has an ID that also appears in the CHECK names of its test file.
The current source and test suite were verified by GitHub Actions on 7 Dec 2026 at commit `ae99d49`: **104 automated test cases, 415 CHECKs, all passed**. The strict C++11 application build, all seven test suites, AddressSanitizer, UndefinedBehaviorSanitizer, and `git diff --check` completed successfully. The later commits only update this test documentation. Subsequent commits only update documentation; no C++ source or test files changed. The manual UI cases at the end are separate and still need a fresh run on the final local build.
Categories follow the official guide, section 09: Normal, Empty, Boundary & single item, Invalid data, Integration, Algorithm.

**H3 (report formatting):** every monetary value displayed in a report has exactly two decimal places (e.g. 100.00, 25.50, 12.35). It is checked by IM-33.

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

## Ownership of the IM cases

Every IM case belongs to exactly **one** file (54 in total):

| File | Owner | IM cases |
|---|---|---|
| `tests/integration_tests.cpp` | Mostafa Mohamed (Part A) | IM-01…IM-17, IM-28, IM-36, IM-37, IM-38, IM-42…IM-43, IM-49…IM-51, IM-53 (27 cases) |
| `tests/manager_services_tests.cpp` | Hala Mohamed (Part B) | IM-18…IM-27, IM-29…IM-35, IM-39…IM-41, IM-45…IM-48, IM-52, IM-54…IM-55 (27 cases) |

Cross-part dependencies. These cases can pass only when **both** parts work:
- Part A cases that also call Part B: IM-17 (process on an empty system), IM-37 (`getLastReceipt`).
- Part B cases that need Part A for setup or Undo: almost all of them use `addInvoice`; IM-26 and IM-41 use `undoLastCorrection`; IM-30 uses `editInvoice`.

### Stack — Wadaa Mahmoud (tests/stack_tests.cpp)

| ID | Category | Input / steps | Expected result | Actual result | Outcome |
|---|---|---|---|---|---|
| ST-01 | Empty | pop() on a new stack | returns false, out unchanged, no crash | 3/3 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| ST-02 | Empty | peek() on a new stack | returns false, no crash | 3/3 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| ST-03 | Single | push A; peek; pop | peek gives A and size stays 1; pop gives A; then isEmpty()==true, size()==0 | 6/6 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| ST-04 | Normal | push A, B, C; pop x3 | pops C, B, A (LIFO); size 3,2,1,0 | 5/5 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| ST-05 | Normal | push X; change the original X; pop | popped copy has the OLD values (full independent copy) | 2/2 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| ST-06 | Boundary | push A, B; pop both; push C; peek; push A (2 items left for the destructor) | both pops true, then empty; peek gives C, size 1; size 2 before the destructor; remaining nodes are released when the stack is destroyed | 3/3 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| ST-07 | Boundary | push 999 invoices; pop 500; push 201 more; pop all remaining; one extra pop | size 999 after pushes; first 500 pops in exact reverse order with all fields; size 499; size 700 after pushing 201 more; all remaining items popped in LIFO order with none lost; empty at the end and extra pop fails | 6/6 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |

### Queue — Mohamed Adel (tests/queue_tests.cpp)

| ID | Category | Input / steps | Expected result | Actual result | Outcome |
|---|---|---|---|---|---|
| QU-01 | Empty | dequeue() on a new queue | returns false, no crash | 3/3 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| QU-02 | Empty | front() on a new queue | returns false, no crash | 2/2 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| QU-03 | Single | enqueue A; front; dequeue | front gives A (size 1); dequeue gives A; then isEmpty()==true | 6/6 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| QU-04 | Normal | enqueue A, B, C; dequeue x3 | dequeues A, B, C (FIFO) | 3/3 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| QU-05 | Boundary | enqueue A; dequeue; enqueue B; front | front is B (head/tail reset correctly after becoming empty) | 3/3 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| QU-06 | Normal | enqueue A,B,C; repeat size() times: dequeue then enqueue | order still A, B, C; size still 3 | 3/3 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| QU-07 | Boundary | 3 empty/refill cycles (enqueue 2, dequeue 2); then enqueue 1 and leave it for the destructor | FIFO in every cycle; empty state correct each time (head and tail reset); size 1 before the destructor; remaining node is released when the queue is destroyed | 2/2 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| QU-08 | Boundary | enqueue 999; dequeue 500; enqueue 300 more; dequeue all; one extra dequeue | exact FIFO order, nothing lost; sizes 999, 499, 799, 0; extra dequeue fails | 5/5 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |

### Singly Linked List / SupplierList — Dmianah Amgad (tests/linkedlist_tests.cpp)

Suite total: 10 cases, 50 CHECKs.

| ID | Category | Input / steps | Expected result | Actual result | Outcome |
|---|---|---|---|---|---|
| LL-01 | Empty | search / remove on a new list; size; isEmpty | search false, remove false, size 0, isEmpty true | 4/4 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| LL-02 | Single | insert and search SUP-01 | inserted; size 1; all supplier fields match | 3/3 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| LL-03 | Invalid | insert SUP-01 twice | second insert false; size stays 1 | 2/2 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| LL-04 | Invalid | search SUP-99 (missing) | false, result unchanged | 2/2 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| LL-05 | Boundary | insert 3; remove the HEAD | head removed; other 2 remain; size 2 | 6/6 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| LL-06 | Boundary | remove the MIDDLE; try to remove a missing ID | middle removed; remaining node and size unchanged | 6/6 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| LL-07 | Boundary | remove the TAIL; insert another supplier | tail updated; new supplier appended in order | 7/7 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| LL-08 | Single | insert 1; remove it; insert again | list empty after remove; new insert works | 9/9 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| LL-09 | Boundary | insert SUP-04; remove it; insert SUP-05 | remove a middle node; insert another supplier; remaining nodes, size and search stay correct | 9/9 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| LL-10 | Normal | display a populated and an empty list | supplier details shown; empty list message correct | 2/2 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |

### BST / InvoiceBST — Mohra Adel (tests/bst_tests.cpp)

Suite total: 15 cases, 59 CHECKs.

| ID | Category | Input / steps | Expected result | Actual result | Outcome |
|---|---|---|---|---|---|
| BS-01 | Empty/Invalid | search INV-999 on empty tree, then on a tree with 3 invoices | false both times | 3/3 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| BS-02 | Invalid | insert INV-001 twice | second insert false; size stays 1 | 3/3 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| BS-03 | Single | root-only tree: insert INV-001; remove INV-001 | remove true; size 0; search false | 4/4 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| BS-04 | Boundary | remove a LEAF | true; others still found; inorder still sorted | 3/3 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| BS-05 | Boundary | remove a node with ONE child | true; its child still found | 3/3 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| BS-06 | Boundary | remove a node with TWO children | true; replaced by inorder successor; inorder sorted | 3/3 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| BS-07 | Boundary | remove the root of a 5-node tree | true; all 4 other invoices remain; root is gone; inorder is sorted | 3/3 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| BS-08 | Normal | insert INV-003, INV-001, INV-002; toArray | array order INV-001, INV-002, INV-003 (inorder sorted) | 3/3 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| BS-09 | Boundary | toArray with capacity smaller than size() | copies exactly 'capacity' items, no overflow | 4/4 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| BS-10 | Normal | insert INV-002, INV-001, INV-003; print traversals | inorder 001,002,003; preorder 002,001,003; postorder 001,003,002 | 5/5 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| BS-11 | Boundary | insert INV-001..INV-010 in order (chain) | all 10 found; documents the O(n) limitation | 3/3 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| BS-12 | Invalid | remove INV-999, INV-045 and "" from a 6-node tree | false; size 6; every invoice and the tree shape (preorder) unchanged | 4/4 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| BS-13 | Boundary | toArray with capacity 0 and -5 | returns 0; nothing written; tree unchanged (capacity <= 0 copies nothing and returns 0) | 4/4 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| BS-14 | Empty | inorder / preorder / postorder / toArray on an empty tree | each traversal prints 'No invoices.'; toArray returns 0, writes nothing; size 0 | 5/5 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| BS-15 | Boundary | remove a two-child node with an immediate successor, and a root with a deep successor that has a right child | both removals preserve the expected tree shape, sorted inorder, successor data and right-child data | 9/9 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |

### Merge Sort, Algorithm category — Wadaa Mahmoud (tests/sorting_tests.cpp)

Suite total: 10 cases, 14 CHECKs.

| ID | Category | Input / steps | Expected result | Actual result | Outcome |
|---|---|---|---|---|---|
| SO-01 | Empty | mergeSortByRemaining(arr, 0) | no crash, nothing changes | 1/1 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| SO-02 | Single | one invoice | unchanged | 1/1 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| SO-03 | Normal | balances 500, 9000, 1200, 0, 3000 | 9000, 3000, 1200, 500, 0 (largest first) | 2/2 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| SO-04 | Boundary | already sorted descending | unchanged | 1/1 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| SO-05 | Boundary | sorted ascending | fully reversed to descending | 2/2 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| SO-06 | Normal | ties: INV-001=700, INV-002=700, INV-003=900 | INV-003, INV-001, INV-002 (stable: ties keep ID order) | 1/1 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| SO-07 | Boundary | odd count (5) and even count (6) | both correctly sorted | 2/2 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| SO-08 | Algorithm | 4 invoices with different type, party, totals and date; balances 100, 400, 300, 200 | INV-002, INV-003, INV-004, INV-001; every field moves together with its invoice | 1/1 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| SO-09 | Algorithm | 12 invoices with repeated balances 900, 500, 250 and 0 | original order is preserved within every equal-balance group | 1/1 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| SO-10 | Algorithm | 999 invoices, deterministic pseudo-random balances (seed 12345, 50 distinct values, many ties) | descending and stable; every ID exactly once; total balance unchanged | 2/2 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |

### InvoiceManager Part A: invoices, validation, Undo — Mostafa Mohamed (tests/integration_tests.cpp)

| ID | Category | Input / steps | Expected result | Actual result | Outcome |
|---|---|---|---|---|---|
| IM-01 | Invalid | add with total = -100; then total 1000000000.01 and exactly 1000000000.00 | -100 rejected, nothing stored, message explains; above 1000000000.00 rejected; exactly 1000000000.00 accepted | 4/4 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-02 | Invalid | add with paid = -1 | rejected | 1/1 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-03 | Invalid | add with paid 6000 > total 5000 | rejected | 1/1 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-04 | Invalid | add INV-001 twice | second rejected (duplicate ID) | 3/3 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-05 | Invalid | add IDs INV-1, INV-0001, ABC-001, INV-01A | all rejected (format INV- + 3 digits) | 3/3 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-06 | Invalid | add PURCHASE with partyID SUP-99 (not registered) | rejected | 2/2 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-07 | Invalid | malformed dates, leap-year dates and invalid invoice fields | invalid input rejected; valid dates accepted and stored | 5/5 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-08 | Normal | add total 12000, paid 5000, remaining typed as 1 | stored remaining = 7000 (input remaining ignored) | 3/3 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-09 | Normal | add unpaid INV-001 and fully paid INV-002 | INV-001 pending, INV-002 not pending | 1/1 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-10 | Invalid | edit INV-001 with identical values | rejected 'No changes'; undo stack size unchanged | 5/5 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-11 | Normal | edit INV-001 total 12000 -> 15000; undo | after undo total 12000, remaining 7000 again | 4/4 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-12 | Integration | queue INV-001, INV-002, INV-003; edit middle INV-002 to Paid; then undo | edit removes INV-002; undo restores it to its original middle position | 4/4 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-13 | Invalid | delete an invoice with remaining > 0 | rejected (outstanding balance); nothing changed | 4/4 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-14 | Normal | delete a Paid invoice | true; findInvoice returns empty ID; not in queue | 3/3 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-15 | Integration | delete a Paid invoice and undo; edit INV-003; add and delete Paid INV-001; add a new INV-001; undo twice | original invoice restored; the new INV-001 is refused while the deletion can be undone; first undo restores INV-001, second undo reverses the older INV-003 edit | 7/7 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-16 | Invalid | delete INV-999 (missing) | rejected; undo stack size unchanged | 3/3 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-17 | Empty | delete / undo / process on an empty system | all return false with clear messages | 4/4 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-28 | Empty | undo with nothing to undo | false 'Nothing to undo' | 3/3 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-36 | Invalid | edit (correction) paidAmount 13000 on total 12000, and paidAmount -1 | both rejected; BST, Queue order, undo stack size unchanged (D5) | 5/5 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-37 | Normal | edit (correction) paidAmount 5000 -> 8000 on total 12000 | remaining 4000; one undo record; lastReceipt UNCHANGED (not a payment) (D5) | 3/3 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-38 | Integration | queue INV-001, paid INV-002, INV-003; edit INV-002 to unpaid; then undo | newly unpaid INV-002 enters at the rear; undo removes it again with no duplicate | 4/4 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-42 | Invalid | SALES INV-001 then PURCHASE INV-001; PURCHASE INV-002 then SALES INV-002 | the second of each pair rejected; the first kept (IDs unique across types) | 6/6 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-43 | Boundary | total 100.004; paid 99.996 on 100.00; paid 99.99 on 100.00 | amounts rounded first: 100.004 stored as 100.00; remaining < MONEY_EPS counts as Paid (not queued); remaining 0.01 is unpaid (queued) | 7/7 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-49 | Integration | syncPending's 4 cases through add/edit | unpaid+absent -> rear; unpaid+present -> same place; paid+present -> removed; paid+absent -> nothing | 6/6 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-50 | Integration | queue INV-001, INV-002, INV-003; edit middle INV-002 total 1000 -> 2000 -> 3000 -> 4000; undo x4 | LIFO restores 3000, 2000, 1000 and keeps the complete queue order unchanged; 4th undo false | 5/5 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-51 | Integration | queue INV-001, INV-002, INV-003; edit middle unpaid INV-002; undo | INV-002 restored in every field and the complete original queue order is preserved | 3/3 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-53 | Invalid | queue A,B,C; one real edit of B (total 2000 -> 2500); edit B date -> 2025-02-29 (non-leap) | rejected; message mentions a valid Gregorian date; date 2026-11-20 and every other field unchanged; queue A,B,C unchanged; the rejected edit pushed no undo record (one undo restores 2000, then the stack is empty) | 7/7 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |

### InvoiceManager Part B: payments, receipts, suppliers, pending view, reports — Hala Mohamed (tests/manager_services_tests.cpp)

Suite total: 27 cases, 131 CHECKs.

| ID | Category | Input / steps | Expected result | Actual result | Outcome |
|---|---|---|---|---|---|
| IM-18 | Empty | processPendingInvoice with empty queue | false; lastReceipt unchanged | 3/3 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-19 | Invalid | pay amount 0 (cash) | rejected; balance, queue order, undo stack, receipt unchanged | 5/5 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-20 | Invalid | pay amount -50 (electronic) | rejected; nothing changed | 3/3 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-21 | Invalid | electronic overpayment with three invoices in the queue | rejected; invoice and full queue unchanged; no receipt or Undo record | 3/3 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-22 | Normal | cash 2000 on balance 7000 | applied 2000, change 0, balance 5000, moved to REAR, one undo record | 5/5 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-23 | Normal | electronic partial payment of 2000 on balance 7000 | balance 5000; receipt applied 2000 with no change; invoice moves to rear | 4/4 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-24 | Normal | electronic 7000 on balance 7000 | Paid; removed from queue; receipt fullyPaid=true | 4/4 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-25 | Normal | cash payment of 10000 on balance 7000 | 7000 applied, 3000 change, invoice fully paid and removed from queue | 4/4 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-26 | Integration | partially pay A in queue A,B,C; then Undo | invoice restored; A remains at the rear; receipt unchanged; no extra Undo record | 5/5 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-27 | Integration | pending INV-001 then INV-002; partial payment on front | front becomes INV-002; INV-001 now last | 3/3 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-29 | Invalid | remove SUP-01 used by an active PURCHASE | rejected | 2/2 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-30 | Integration | edit INV-001 partyID SUP-01 -> SUP-02; remove SUP-01 | rejected (undo history references SUP-01); undo stack size and top unchanged | 5/5 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-31 | Normal | remove an unused supplier | true; supplier count decreases | 7/7 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-32 | Invalid | add supplier with duplicate ID / empty name | rejected | 5/5 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-33 | Normal | Report 1 after the scenario | totals correct; money uses two decimals; current data shown | 3/3 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-34 | Empty | all 4 reports on an empty system | each prints a clear 'no data' message | 5/5 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-35 | Normal | Report 4 (Merge Sort) then Report 2 | report 4 largest balance first; report 2 still sorted by ID (BST untouched) | 2/2 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-39 | Normal | PURCHASE invoice, balance 7000, cash 7500 | applied 7000, change 500 (returned to the factory by the supplier), Paid (D4) | 3/3 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-40 | Integration | queue A, B, C; attempt electronic overpayment on A | rejected; invoice, queue order, receipt and Undo history unchanged | 4/4 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-41 | Integration | partially pay A in queue A, B, C; then Undo | balance restored; queue remains B, C, A (A stays at rear) | 3/3 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-45 | Normal | Queue A,B,C; cash overpayment on A, then partial electronic payment on B | receipts are correct; A is paid and removed; B moves behind C | 10/10 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-46 | Invalid | After a successful cash payment of 2000 on A (queue B, A): pay 0 (cash), then electronic 99999 | both rejected; lastReceipt is still the earlier successful one (every field); invoice B and queue B, A unchanged; the next undo is the successful payment (A back to balance 7000) | 5/5 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-47 | Normal | Add INV-002, INV-001, INV-003 (in this order); print Report 3 preorder and postorder | preorder INV-002, INV-001, INV-003; postorder INV-001, INV-003, INV-002 | 2/2 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-48 | Integration | Add INV-001 (1000/0), INV-002 (9000/0), INV-003 (500/500, Paid); cash 300 on the front (queue INV-002, INV-001; one undo record); run Reports 1, 2, 3 (pre and post) and 4 | all three invoices unchanged (Report 4 sorted a copy); queue still INV-002, INV-001; lastReceipt unchanged; undo still works (INV-001 back to balance 1000) | 4/4 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-52 | Invalid | NaN, positive infinity and negative infinity payment amounts | all rejected; invoices, queue, receipt and Undo history unchanged | 20/20 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-54 | Invalid | use an invalid PaymentMethod after a valid payment | rejected; invoice, queue, receipt and Undo history unchanged | 6/6 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
| IM-55 | Boundary | use DBL_MAX as a cash payment after a valid payment | rejected by the 1000000000.00 EGP limit; invoice, queue, receipt and Undo history unchanged | 6/6 CHECKs passed in GitHub Actions (7 Dec 2026, `ae99d49`) | PASS |
### Console menu - manual tests (src/main.cpp)

Owner: Mostafa Mohamed (main.cpp). Earlier manual runs are historical only. All UI cases must be repeated on the exact final commit after the latest changes; none is marked PASS for this head.

| ID | Category | Input / steps | Expected result | Actual result | Outcome |
|---|---|---|---|---|---|
| UI-01 | Invalid | main menu input: abc | re-asks 'Choose a whole number from 0 to 9'; no crash | Full Build: 'abc' was rejected with 'Choose a whole number from 0 to 9.'; returned to Choice; no crash | PENDING (rerun on current final head) |
| UI-02 | Invalid | main menu input: 12 and -1 | re-asks; no crash | Full Build: both '12' and '-1' were rejected with 'Choose a whole number from 0 to 9.'; returned to Choice after each; no crash | PENDING (rerun on current final head) |
| UI-03 | Invalid | main menu input: 99999999999999999999 | re-asks; no overflow | Full Build: the oversized integer was rejected with 'Choose a whole number from 0 to 9.'; returned to Choice; no overflow or crash | PENDING (rerun on current final head) |
| UI-04 | Boundary | send Ctrl+Z, then Enter, at the main menu Choice prompt | prints 'Input closed. Goodbye.' and exits cleanly | Full Build: Ctrl+Z then Enter at the main menu printed 'Input closed. Goodbye.' and returned to PowerShell cleanly | PENDING (rerun on current final head) |
| UI-05 | Invalid | amount prompt input: 12abc, then retry with 100 | rejects non-numeric input and re-asks for a number | Full Build: '12abc' was rejected with 'Please enter a number, e.g. 1500 or 1500.50'; the amount prompt reappeared; '100' was accepted as numeric input. The invoice was not saved because the supplied test supplier ID was not registered; this case verifies amount validation only | PENDING (rerun on current final head) |
| UI-06 | Invalid | payment method input: X | re-asks 'Choose C or E' | Manual run (4 Dec 2026), INV-003 next in line: 'X' printed 'Choose C or E.' and the method was asked again; then 'C' and 400 gave '[OK] Payment accepted. Invoice fully paid.' with a correct receipt (applied 400.00, change 0.00, PAID, removed from queue); no crash | PENDING (rerun on current final head) |
| UI-07 | Normal | delete flow answer 'n' to confirmation | 'Cancelled. Nothing was changed.' | Manual run (4 Dec 2026): delete INV-001 (paid) showed its details; answering 'n' printed 'Cancelled. Nothing was changed.' | PENDING (rerun on current final head) |
| UI-08 | Normal | menu shows 9 options + Exit, reports submenu shows 4 reports | as listed in README | Full Build: main menu displayed options 1-9 and 0 Exit; Reports submenu displayed options 1-4 and 0 Back: Summary and system status, All invoices sorted by ID (BST inorder), Tree traversals (BST preorder + postorder), Outstanding balances (Merge Sort) | PENDING (rerun on current final head) |
| UI-09 | Normal | edit flow: change paid amount, answer n at confirmation | shows old -> new values; 'Cancelled. Nothing was changed.' | Manual run (4 Dec 2026), INV-103 (total 100, paid 20): Enter kept type, party, date and total; paid 30 showed 'Paid amount : 20.00 -> 30.00'; answering 'n' printed 'Cancelled. Nothing was changed.' | PENDING (rerun on current final head) |
| UI-10 | Normal | edit flow: press Enter for every field (no changes) | prints '(none)' and 'Nothing was changed.'; no [FAILED] message; no Undo record | 7 Dec 2026, INV-001 (total 100, paid 20): '(none)' and 'Nothing was changed.' were printed; the next Undo said 'Nothing to undo.' | PENDING (rerun on current final head) |
| UI-11 | Invalid | delete flow on an unpaid invoice | shows the invoice, says it is not fully paid and cannot be deleted; does not ask for confirmation | 7 Dec 2026, INV-001 (total 100, paid 20): 'This invoice is not fully paid, so it cannot be deleted.' was printed without the confirmation question; INV-001 was still found afterwards | PENDING (rerun on current final head) |
