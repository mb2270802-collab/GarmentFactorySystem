# Test Cases (official testing table: input, expected, actual, outcome)

Every case has an ID that also appears as a `TODO` in its test file.
When a module is implemented, run its test file and fill in **Actual result** and **Outcome** (PASS / FAIL).
Categories follow the official guide, section 09: Normal, Empty, Boundary & single item, Invalid data, Integration, Algorithm.

## Ownership of the IM cases

Every IM case belongs to exactly **one** file (41 in total):

| File | Owner | IM cases |
|---|---|---|
| `tests/integration_tests.cpp` | Mostafa Mohamed (Part A) | IM-01…IM-17, IM-28, IM-36, IM-37, IM-38 (21 cases) |
| `tests/manager_services_tests.cpp` | Hala Mohamed (Part B) | IM-18…IM-27, IM-29…IM-35, IM-39, IM-40, IM-41 (20 cases) |

Cross-part dependencies. These cases can pass only when **both** parts work:
- Part A cases that also call Part B: IM-17 (process on an empty system), IM-37 (`getLastReceipt`).
- Part B cases that need Part A for setup or Undo: almost all of them use `addInvoice`; IM-26 and IM-41 use `undoLastCorrection`; IM-30 uses `editInvoice`.

### Stack — Wadaa Mahmoud (tests/stack_tests.cpp)

> **Actual results in this table:** review run on 2026-12-02 in the team leader's session, with AI assistance (Claude Code): `g++ -std=c++11 -Wall -Wextra -pedantic -Werror`, also under AddressSanitizer/UBSan. **Wadaa Mahmoud has not yet confirmed these results with her own run.**

| ID | Category | Input / steps | Expected result | Actual result | Outcome |
|---|---|---|---|---|---|
| ST-01 | Empty | pop() on a new stack | returns false, out unchanged, no crash | 3/3 CHECKs passed (review run; owner confirmation pending) | PASS |
| ST-02 | Empty | peek() on a new stack | returns false, no crash | 3/3 CHECKs passed (review run; owner confirmation pending) | PASS |
| ST-03 | Single | push A; peek; pop | peek gives A and size stays 1; pop gives A; then isEmpty()==true, size()==0 | 6/6 CHECKs passed (review run; owner confirmation pending) | PASS |
| ST-04 | Normal | push A, B, C; pop x3 | pops C, B, A (LIFO); size 3,2,1,0 | 5/5 CHECKs passed (review run; owner confirmation pending) | PASS |
| ST-05 | Normal | push X; change the original X; pop | popped copy has the OLD values (full independent copy) | 2/2 CHECKs passed (review run; owner confirmation pending) | PASS |
| ST-06 | Boundary | push A, B; pop both; push C; peek; push A (2 items left for the destructor) | both pops true, then empty; peek gives C, size 1; size 2 before the destructor; no leak under AddressSanitizer | 3/3 CHECKs passed (review run; owner confirmation pending) | PASS |
| ST-07 | Boundary | push 999 items; pop 500; push 201; pop all 700; one extra pop | LIFO order with all fields kept; sizes 999, 499, 700, 0; extra pop returns false, out unchanged | 6/6 CHECKs passed (review run; owner confirmation pending) | PASS |

### Queue — Mohamed Adel (tests/queue_tests.cpp)

| ID | Category | Input / steps | Expected result | Actual result | Outcome |
|---|---|---|---|---|---|
| QU-01 | Empty | dequeue() on a new queue | returns false, no crash | _not run yet (module not implemented)_ | PENDING |
| QU-02 | Empty | front() on a new queue | returns false, no crash | _not run yet (module not implemented)_ | PENDING |
| QU-03 | Single | enqueue A; front; dequeue | front gives A (size 1); dequeue gives A; then isEmpty()==true | _not run yet (module not implemented)_ | PENDING |
| QU-04 | Normal | enqueue A, B, C; dequeue x3 | dequeues A, B, C (FIFO) | _not run yet (module not implemented)_ | PENDING |
| QU-05 | Boundary | enqueue A; dequeue; enqueue B; front | front is B (head/tail reset correctly after becoming empty) | _not run yet (module not implemented)_ | PENDING |
| QU-06 | Normal | enqueue A,B,C; repeat size() times: dequeue then enqueue | order still A, B, C; size still 3 | _not run yet (module not implemented)_ | PENDING |
| QU-07 | Boundary | (array version only) wrap around the end and grow past capacity | FIFO order kept | _not run yet (module not implemented)_ | PENDING |

### Singly Linked List / SupplierList — Dmianah Amgad (tests/linkedlist_tests.cpp)

| ID | Category | Input / steps | Expected result | Actual result | Outcome |
|---|---|---|---|---|---|
| LL-01 | Empty | search / remove on a new list; size; isEmpty | search false, remove false, size 0, isEmpty true | _not run yet (module not implemented)_ | PENDING |
| LL-02 | Single | insert SUP-01; search SUP-01 | insert true; search true with same data; size 1 | _not run yet (module not implemented)_ | PENDING |
| LL-03 | Invalid | insert SUP-01 twice | second insert false; size stays 1 | _not run yet (module not implemented)_ | PENDING |
| LL-04 | Invalid | search SUP-99 (missing) | false, result unchanged | _not run yet (module not implemented)_ | PENDING |
| LL-05 | Boundary | insert 3; remove the HEAD | true; other 2 still found; size 2 | _not run yet (module not implemented)_ | PENDING |
| LL-06 | Boundary | insert 3; remove the MIDDLE | true; head and tail still found | _not run yet (module not implemented)_ | PENDING |
| LL-07 | Boundary | insert 3; remove the TAIL | true; insert after it appends correctly | _not run yet (module not implemented)_ | PENDING |
| LL-08 | Single | insert 1; remove it; insert again | list empty after remove; new insert works | _not run yet (module not implemented)_ | PENDING |

### BST / InvoiceBST — Mohra Adel (tests/bst_tests.cpp)

| ID | Category | Input / steps | Expected result | Actual result | Outcome |
|---|---|---|---|---|---|
| BS-01 | Empty/Invalid | search INV-999 on empty tree, then on a tree with 3 invoices | false both times | _not run yet (module not implemented)_ | PENDING |
| BS-02 | Invalid | insert INV-001 twice | second insert false; size stays 1 | _not run yet (module not implemented)_ | PENDING |
| BS-03 | Single | root-only tree: insert INV-001; remove INV-001 | remove true; size 0; search false | _not run yet (module not implemented)_ | PENDING |
| BS-04 | Boundary | remove a LEAF | true; others still found; inorder still sorted | _not run yet (module not implemented)_ | PENDING |
| BS-05 | Boundary | remove a node with ONE child | true; its child still found | _not run yet (module not implemented)_ | PENDING |
| BS-06 | Boundary | remove a node with TWO children | true; replaced by inorder successor; inorder sorted | _not run yet (module not implemented)_ | PENDING |
| BS-07 | Boundary | remove the ROOT of a 5-node tree | true; all 4 others found | _not run yet (module not implemented)_ | PENDING |
| BS-08 | Normal | insert INV-003, INV-001, INV-002; toArray | array order INV-001, INV-002, INV-003 (inorder sorted) | _not run yet (module not implemented)_ | PENDING |
| BS-09 | Boundary | toArray with capacity smaller than size() | copies exactly 'capacity' items, no overflow | _not run yet (module not implemented)_ | PENDING |
| BS-10 | Normal | insert INV-002, INV-001, INV-003; print traversals | inorder 001,002,003; preorder 002,001,003; postorder 001,003,002 | _not run yet (module not implemented)_ | PENDING |
| BS-11 | Boundary | insert INV-001..INV-010 in order (chain) | all 10 found; documents the O(n) limitation | _not run yet (module not implemented)_ | PENDING |

### Merge Sort, Algorithm category — Wadaa Mahmoud (tests/sorting_tests.cpp)

> **Actual results in this table:** review run on 2026-12-02 in the team leader's session, with AI assistance (Claude Code): `g++ -std=c++11 -Wall -Wextra -pedantic -Werror`, also under AddressSanitizer/UBSan. **Wadaa Mahmoud has not yet confirmed these results with her own run.**

| ID | Category | Input / steps | Expected result | Actual result | Outcome |
|---|---|---|---|---|---|
| SO-01 | Empty | mergeSortByRemaining(arr, 0) | no crash, nothing changes | 1/1 CHECK passed (review run; owner confirmation pending) | PASS |
| SO-02 | Single | one invoice | unchanged | 1/1 CHECK passed (review run; owner confirmation pending) | PASS |
| SO-03 | Normal | balances 500, 9000, 1200, 0, 3000 | 9000, 3000, 1200, 500, 0 (largest first) | 2/2 CHECKs passed (review run; owner confirmation pending) | PASS |
| SO-04 | Boundary | already sorted descending | unchanged | 1/1 CHECK passed (review run; owner confirmation pending) | PASS |
| SO-05 | Boundary | sorted ascending | fully reversed to descending | 2/2 CHECKs passed (review run; owner confirmation pending) | PASS |
| SO-06 | Normal | ties: INV-001=700, INV-002=700, INV-003=900 | INV-003, INV-001, INV-002 (stable: ties keep ID order) | 1/1 CHECK passed (review run; owner confirmation pending) | PASS |
| SO-07 | Boundary | odd count (5) and even count (6) | both correctly sorted | 2/2 CHECKs passed (review run; owner confirmation pending) | PASS |
| SO-08 | Algorithm | 4 invoices with different type, party, totals and date; balances 100, 400, 300, 200 | INV-002, INV-003, INV-004, INV-001; every field moves together with its invoice | 1/1 CHECK passed (review run; owner confirmation pending) | PASS |
| SO-09 | Algorithm | 12 invoices, balances 500, 900, 500, 0, 900, 500, 0, 900, 250, 500, 0, 250 | 002, 005, 008, 001, 003, 006, 010, 009, 012, 004, 007, 011 (ties keep their original order) | 1/1 CHECK passed (review run; owner confirmation pending) | PASS |
| SO-10 | Algorithm | 999 invoices, pseudo-random balances (only 50 values, many ties) | descending and stable; every ID exactly once; total balance unchanged | 2/2 CHECKs passed (review run; owner confirmation pending) | PASS |

### InvoiceManager Part A: invoices, validation, Undo — Mostafa Mohamed (tests/integration_tests.cpp)

| ID | Category | Input / steps | Expected result | Actual result | Outcome |
|---|---|---|---|---|---|
| IM-01 | Invalid | add with total = -100 | rejected; nothing stored; message explains | _not run yet (module not implemented)_ | PENDING |
| IM-02 | Invalid | add with paid = -1 | rejected | _not run yet (module not implemented)_ | PENDING |
| IM-03 | Invalid | add with paid 6000 > total 5000 | rejected | _not run yet (module not implemented)_ | PENDING |
| IM-04 | Invalid | add INV-001 twice | second rejected (duplicate ID) | _not run yet (module not implemented)_ | PENDING |
| IM-05 | Invalid | add IDs INV-1, INV-0001, ABC-001, INV-01A | all rejected (format INV- + 3 digits) | _not run yet (module not implemented)_ | PENDING |
| IM-06 | Invalid | add PURCHASE with partyID SUP-99 (not registered) | rejected | _not run yet (module not implemented)_ | PENDING |
| IM-07 | Invalid | add with date 2026/11/20 or empty | rejected | _not run yet (module not implemented)_ | PENDING |
| IM-08 | Normal | add total 12000, paid 5000, remaining typed as 1 | stored remaining = 7000 (input remaining ignored) | _not run yet (module not implemented)_ | PENDING |
| IM-09 | Normal | add unpaid INV-001 and fully paid INV-002 | INV-001 pending, INV-002 not pending | _not run yet (module not implemented)_ | PENDING |
| IM-10 | Invalid | edit INV-001 with identical values | rejected 'No changes'; undo stack size unchanged | _not run yet (module not implemented)_ | PENDING |
| IM-11 | Normal | edit INV-001 total 12000 -> 15000; undo | after undo total 12000, remaining 7000 again | _not run yet (module not implemented)_ | PENDING |
| IM-12 | Integration | edit INV-001 paid -> 12000 (Paid); then undo | edit: leaves queue; undo: unpaid again and back in queue (rear) | _not run yet (module not implemented)_ | PENDING |
| IM-13 | Invalid | delete an invoice with remaining > 0 | rejected (outstanding balance); nothing changed | _not run yet (module not implemented)_ | PENDING |
| IM-14 | Normal | delete a Paid invoice | true; findInvoice returns empty ID; not in queue | _not run yet (module not implemented)_ | PENDING |
| IM-15 | Integration | delete Paid INV-002; undo | INV-002 restored with the same values | _not run yet (module not implemented)_ | PENDING |
| IM-16 | Invalid | delete INV-999 (missing) | rejected; undo stack size unchanged | _not run yet (module not implemented)_ | PENDING |
| IM-17 | Empty | delete / undo / process on an empty system | all return false with clear messages | _not run yet (module not implemented)_ | PENDING |
| IM-28 | Empty | undo with nothing to undo | false 'Nothing to undo' | _not run yet (module not implemented)_ | PENDING |
| IM-36 | Invalid | edit (correction) paidAmount 13000 on total 12000, and paidAmount -1 | both rejected; BST, Queue order, undo stack size unchanged (D5) | _not run yet (module not implemented)_ | PENDING |
| IM-37 | Normal | edit (correction) paidAmount 5000 -> 8000 on total 12000 | remaining 4000; one undo record; lastReceipt UNCHANGED (not a payment) (D5) | _not run yet (module not implemented)_ | PENDING |
| IM-38 | Integration | edit (correction) a Paid invoice: paidAmount 12000 -> 10000 | unpaid again; enters the queue at the REAR; undo makes it Paid and removes it (D5, D3) | _not run yet (module not implemented)_ | PENDING |

### InvoiceManager Part B: payments, receipts, suppliers, pending view, reports — Hala Mohamed (tests/manager_services_tests.cpp)

| ID | Category | Input / steps | Expected result | Actual result | Outcome |
|---|---|---|---|---|---|
| IM-18 | Empty | processPendingInvoice with empty queue | false; lastReceipt unchanged | _not run yet (module not implemented)_ | PENDING |
| IM-19 | Invalid | pay amount 0 (cash) | rejected; balance, queue order, undo stack, receipt unchanged | _not run yet (module not implemented)_ | PENDING |
| IM-20 | Invalid | pay amount -50 (electronic) | rejected; nothing changed | _not run yet (module not implemented)_ | PENDING |
| IM-21 | Invalid | electronic 8000 on balance 7000 | rejected; nothing changed (atomic) | _not run yet (module not implemented)_ | PENDING |
| IM-22 | Normal | cash 2000 on balance 7000 | applied 2000, change 0, balance 5000, moved to REAR, one undo record | _not run yet (module not implemented)_ | PENDING |
| IM-23 | Normal | electronic 2000 on balance 7000 | applied 2000, balance 5000, moved to rear | _not run yet (module not implemented)_ | PENDING |
| IM-24 | Normal | electronic 7000 on balance 7000 | Paid; removed from queue; receipt fullyPaid=true | _not run yet (module not implemented)_ | PENDING |
| IM-25 | Normal | cash 10000 on balance 7000 | applied 7000, change 3000, Paid, removed from queue | _not run yet (module not implemented)_ | PENDING |
| IM-26 | Integration | after IM-22: undo | balance back to 7000; invoice in queue (rear); undo stack back to previous size | _not run yet (module not implemented)_ | PENDING |
| IM-27 | Integration | pending INV-001 then INV-002; partial payment on front | front becomes INV-002; INV-001 now last | _not run yet (module not implemented)_ | PENDING |
| IM-29 | Invalid | remove SUP-01 used by an active PURCHASE | rejected | _not run yet (module not implemented)_ | PENDING |
| IM-30 | Integration | edit INV-001 partyID SUP-01 -> SUP-02; remove SUP-01 | rejected (undo history references SUP-01); undo stack size and top unchanged | _not run yet (module not implemented)_ | PENDING |
| IM-31 | Normal | remove an unused supplier | true; supplier count decreases | _not run yet (module not implemented)_ | PENDING |
| IM-32 | Invalid | add supplier with duplicate ID / empty name | rejected | _not run yet (module not implemented)_ | PENDING |
| IM-33 | Normal | Report 1 after the scenario | counts match BST/Queue/Stack/List sizes; receivables/payables correct | _not run yet (module not implemented)_ | PENDING |
| IM-34 | Empty | all 4 reports on an empty system | each prints a clear 'no data' message | _not run yet (module not implemented)_ | PENDING |
| IM-35 | Normal | Report 4 (Merge Sort) then Report 2 | report 4 largest balance first; report 2 still sorted by ID (BST untouched) | _not run yet (module not implemented)_ | PENDING |
| IM-39 | Normal | PURCHASE invoice, balance 7000, cash 7500 | applied 7000, change 500 (returned to the factory by the supplier), Paid (D4) | _not run yet (module not implemented)_ | PENDING |
| IM-40 | Integration | queue A,B,C; electronic overpayment on A (rejected) | queue still A,B,C in the same order; undo stack and lastReceipt unchanged (D3 atomic) | _not run yet (module not implemented)_ | PENDING |
| IM-41 | Integration | after a successful partial payment on A (queue B,C,A): undo | A's balance restored; queue B,C,A (A stays at the rear, D3) | _not run yet (module not implemented)_ | PENDING |

### Console menu - manual tests (src/main.cpp)

Owner: Mostafa Mohamed (main.cpp). main.cpp is already implemented, so these can be run now. Results below were recorded with the stub build.

| ID | Category | Input / steps | Expected result | Actual result | Outcome |
|---|---|---|---|---|---|
| UI-01 | Invalid | main menu input: abc | re-asks 'Choose a number from 0 to 9'; no crash | Re-asked 'Choose a number from 0 to 9.'; no crash | PASS |
| UI-02 | Invalid | main menu input: 12 and -1 | re-asks; no crash | Both inputs re-asked (2 messages); no crash | PASS |
| UI-03 | Invalid | main menu input: 99999999999999999999 | re-asks; no overflow | Re-asked; no overflow | PASS |
| UI-04 | Boundary | input ends (Ctrl+Z / Ctrl+D) at any prompt | prints 'Input closed. Goodbye.' and exits cleanly | 'Input closed. Goodbye.' mid-form and on empty input | PASS |
| UI-05 | Invalid | amount prompt input: 12abc | re-asks for a number | 'Please enter a number, e.g. 1500 or 1500.50' then re-asked | PASS |
| UI-06 | Invalid | payment method input: X | re-asks 'Choose C or E' | Not reachable with stubs: nextPendingInvoice() stub returns empty, so the menu prints 'No pending invoices.' before asking the method | BLOCKED (needs InvoiceManager Part B) |
| UI-07 | Normal | delete flow answer 'n' to confirmation | 'Cancelled. Nothing was changed.' | Not reachable with stubs: findInvoice() stub returns 'not found' before the confirmation | BLOCKED (needs InvoiceManager Part A) |
| UI-08 | Normal | menu shows 9 options + Exit, reports submenu shows 4 reports | as listed in README | Main menu 1-9 + 0 Exit; Reports 1-4 + 0 Back (15 distinct lines) | PASS |
| UI-09 | Normal | edit flow: change paid amount, answer n at confirmation | shows old -> new values; 'Cancelled. Nothing was changed.' | Not reachable with stubs: findInvoice() stub returns 'not found' before the old -> new screen | BLOCKED (needs InvoiceManager Part A) |
