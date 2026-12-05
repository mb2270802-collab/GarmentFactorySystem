# Invoice Processing Desk — Children's Garment Factory

**CS212 Data Structures — Project #66**
Faculty of Information Technology, MUST

A C++ console application that manages purchase and sales invoices for a children's
garment factory. All data structures (Stack, Queue, Singly Linked List, BST) and the
course algorithm (Merge Sort) are implemented manually, with no STL containers.

The application implements invoice management, payments, supplier records, pending-invoice
processing, and financial reports. It uses the required manually implemented data structures
and Merge Sort algorithm. Automated tests are documented in [`tests/README.md`](tests/README.md)
and [`tests/TEST_CASES.md`](tests/TEST_CASES.md).


## Team

Practical section: **7205**

| # | Full name | University ID | Module(s) | Branch | Main files |
|---|---|---|---|---|---|
| 1 | Mostafa Mohamed (Team Leader) | 200071986 | InvoiceManager Part A (invoice CRUD, validation, edit, delete, Undo); main program, integration, shared interfaces, documentation, PR review | `feature/leader-invoices` | `src/invoice_manager.cpp`, `src/main.cpp`, `include/models.h`, public header sections, docs |
| 2 | Wadaa Mahmoud | 200072058 | Stack + Merge Sort | `feature/stack-sorting` | `src/stack.cpp`, `src/sorting.cpp` |
| 3 | Mohamed Adel | 200077520 | Queue | `feature/queue` | `src/queue.cpp` |
| 4 | Dmianah Amgad | 200072057 | Singly Linked List / SupplierList | `feature/linkedlist` | `src/linkedlist.cpp` |
| 5 | Mohra Adel | 200068618 | Binary Search Tree / InvoiceBST | `feature/bst` | `src/bst.cpp` |
| 6 | Hala Mohamed | 200069184 | InvoiceManager Part B (payments, receipts, suppliers, pending view, four reports) | `feature/manager-services` | `src/invoice_manager_services.cpp` |

Full file ownership: [`docs/MODULES.md`](docs/MODULES.md). Nobody commits directly to `main`: every member works on their own branch and opens a Pull Request; Mostafa reviews and merges ([`docs/GIT_WORKFLOW.md`](docs/GIT_WORKFLOW.md)).


## Data structures used and why

| Structure | Used for | Why this structure |
|---|---|---|
| Stack (LIFO) | Undo of invoice corrections, deletions and payments | The most recent change is the first one undone |
| Queue (FIFO) | IDs of invoices that still have a balance | The oldest unpaid invoice is processed first; a partially paid invoice moves to the rear |
| Singly Linked List | Supplier (vendor) records | Dynamic size, simple insert/delete, sequential traversal is enough |
| BST (key = invoiceID) | Main storage of all invoices | Search by unique ID; inorder traversal gives invoices sorted by ID |
| Merge Sort | Report 4: invoices ranked by outstanding balance | O(n log n) in every case and stable (ties keep ID order) |

## Project structure

```
GarmentFactorySystem/
├── include/                 # headers (shared interfaces)
│   ├── models.h  stack.h  queue.h  linkedlist.h  bst.h
│   ├── sorting.h            # Merge Sort (course algorithm)
│   └── invoice_manager.h
├── src/                     # implementations
│   ├── main.cpp  stack.cpp  queue.cpp  linkedlist.cpp  bst.cpp
│   ├── sorting.cpp
│   ├── invoice_manager.cpp           # InvoiceManager Part A (invoices, validation, Undo)
│   └── invoice_manager_services.cpp  # InvoiceManager Part B (payments, suppliers, reports)
├── tests/
│   ├── test_utils.h         # tiny CHECK() helper
│   ├── stack_tests.cpp  queue_tests.cpp  linkedlist_tests.cpp  bst_tests.cpp
│   ├── sorting_tests.cpp  integration_tests.cpp  manager_services_tests.cpp
│   ├── TEST_CASES.md        # official testing table (input / expected / actual / outcome)
│   └── README.md
├── docs/
│   ├── DESIGN_DECISIONS.md  MODULES.md  GIT_WORKFLOW.md
│   ├── REPORT_OUTLINE.md  SUBMISSION.md
│   ├── project_report.pdf   # (final submission)
│   └── screenshots/
├── .github/pull_request_template.md
├── .gitignore
└── README.md
```

## How to build and run

Requires any C++11 (or newer) compiler. From the project root:

```bash
g++ -std=c++11 -Wall -Wextra src/*.cpp -o invoice_desk
./invoice_desk          # Windows: invoice_desk.exe
```

**IDE (Code::Blocks / Visual Studio / CLion):** add all files from `src/` and `include/`
to the project. No extra include settings are needed, because the `.cpp` files use
`#include "../include/..."`.

## Main menu

```
1. Add new invoice
2. Search invoice by ID
3. Edit invoice
4. Delete invoice                         (only fully paid invoices)
5. Undo last change (edit, payment or delete)
6. Manage suppliers                       (add / remove / search / display)
7. View pending invoices
8. Process next pending invoice (payment) (cash or electronic, partial or full)
9. Reports
0. Exit
```

Reports: **1** summary and system status (counts of every structure, sales, purchases, receivables,
payables) · **2** all invoices sorted by ID (BST inorder) · **3** tree traversals (BST preorder +
postorder) · **4** outstanding balances (Merge Sort).

## Invoice lifecycle

1. **Add:** validate (ID `INV-###`, unique, date must be a valid Gregorian date in `YYYY-MM-DD` form, amounts, supplier for purchases), compute `remaining = total - paid`, insert into the BST, and enqueue the ID if it is unpaid.
2. **Edit (administrative correction):** the menu shows old → new values and asks for confirmation; the manager validates with the same rules as Add, including the date (`0 ≤ paid ≤ total`), pushes the old copy to the Stack, recalculates the remaining amount, updates the BST and syncs the Queue. Edits that change nothing are rejected. A corrected paid amount is **not** a payment: no receipt is produced.
3. **Pay (menu 8):** pay the oldest pending invoice. A partial payment moves it to the rear of the Queue; a full payment removes it. Cash may exceed the balance: only the balance is applied and the rest is change (SALES: returned to the customer; PURCHASE: returned to the factory by the supplier). Electronic payments may not exceed the balance. A receipt is shown. A failed payment changes nothing.
4. **Delete:** only for Paid invoices; the old copy goes to the Stack.
5. **Undo:** restores the newest full Invoice snapshot. The target ID is removed from the Queue if present; if the restored invoice is unpaid, it is enqueued at the rear. Paid invoices remain outside the Queue. The relative order of all other Queue entries is preserved. If Undo fails, the original BST, Queue, Stack and lastReceipt remain unchanged.

## Big-O summary

| Operation | Complexity |
|---|---|
| Stack push / pop / peek / size | O(1) |
| Queue enqueue / dequeue / front / size | O(1) |
| Supplier insert / remove / search / display | O(s) |
| BST insert / search / remove | O(h): O(log n) for random IDs, **O(n) for our sequential IDs** (see Limitations) |
| BST inorder / preorder / postorder / toArray | O(n) |
| Queue synchronization after edit | O(p) |
| Queue restoration during Undo | O(p) |
| View pending invoices | O(p · h) |
| Supplier deletion check (invoices + undo history) | O(n + u) |
| Merge Sort (report 4) | O(n log n) time, O(n) extra memory |

n = invoices, p = pending invoices, s = suppliers, u = undo records, h = tree height.

## Limitations

- **The BST becomes a chain.** IDs are created in order (`INV-001`, `INV-002`, …), so every new
  invoice is inserted as a right child, h = n, and search becomes O(n). A self-balancing tree
  (AVL, covered in the course) would keep it O(log n).
- Data is kept in memory only; it is lost when the program exits.
- Undo puts a restored unpaid invoice at the rear of the queue, not at its old position.

## Usage examples (demo scenarios, beyond basic CRUD)

**Scenario 1: purchase correction with Undo (Linked List + BST + Stack + Queue)**
1. Suppliers → add `SUP-01, Cairo Cotton Co., 01001234567`.
2. Add `INV-001`, PURCHASE, `SUP-01`, `2026-11-20`, total 12000, paid 5000 → remaining 7000, pending.
3. Edit `INV-001`: total 15000 by mistake → remaining 10000.
4. Undo → total 12000, remaining 7000 again.
5. Try to remove `SUP-01` → rejected (an invoice uses it).

**Scenario 2: payment collection cycle (Queue + Stack + Merge Sort)**
1. Add `INV-002` SALES `CUST-01` total 20000 paid 15000, then `INV-003` SALES `CUST-02` total 8000 paid 0.
2. View pending → `INV-001`, `INV-002`, `INV-003` (oldest first).
3. Process next → cash 2000 on `INV-001` → balance 5000, moves to the rear.
4. Process next → electronic 6000 on `INV-002` (balance 5000) → rejected, nothing changes.
5. Process next → cash 6000 on `INV-002` → applied 5000, change 1000, Paid, leaves the queue.
6. Reports → 4 (balances ranked by Merge Sort) and 3 (preorder + postorder).
7. Delete `INV-002` (Paid) → Undo → it is back.

## Test cases

See [`tests/README.md`](tests/README.md) and [`tests/TEST_CASES.md`](tests/TEST_CASES.md).

## Team workflow and submission

See [`docs/GIT_WORKFLOW.md`](docs/GIT_WORKFLOW.md), [`docs/MODULES.md`](docs/MODULES.md),
[`docs/DESIGN_DECISIONS.md`](docs/DESIGN_DECISIONS.md) and [`docs/SUBMISSION.md`](docs/SUBMISSION.md).

## Acknowledgements

AI assistance (Claude) was used for planning, interface design and review. Every member wrote,
tested and can explain their own module. _TODO: adjust this statement to the university policy._

## Screenshots

_TODO: labelled screenshots of both scenarios in `docs/screenshots/`._
