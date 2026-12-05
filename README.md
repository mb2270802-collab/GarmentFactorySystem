# Invoice Processing Desk — Children's Garment Factory

**CS212 Data Structures — Project #66**
Faculty of Information Technology, MUST

This is a C++ console program for a children's garment factory. It keeps track of
purchase and sales invoices, payments, suppliers and unpaid balances.

We wrote all the data structures ourselves (Stack, Queue, Singly Linked List and BST)
and the Merge Sort algorithm. The program does not use any STL containers.

## Team

Practical section: **7205**

| # | Name | University ID | Part | Branch | Main files |
|---|---|---|---|---|---|
| 1 | Mostafa Mohamed (Team Leader) | 200071986 | InvoiceManager Part A (add, edit, delete, Undo), main menu, integration tests, docs | `feature/leader-invoices` | `src/invoice_manager.cpp`, `src/main.cpp`, `include/models.h` |
| 2 | Wadaa Mahmoud | 200072058 | Stack and Merge Sort | `feature/stack-sorting` | `src/stack.cpp`, `src/sorting.cpp` |
| 3 | Mohamed Adel | 200077520 | Queue | `feature/queue` | `src/queue.cpp` |
| 4 | Dmianah Amgad | 200072057 | Singly Linked List (SupplierList) | `feature/linkedlist` | `src/linkedlist.cpp` |
| 5 | Mohra Adel | 200068618 | Binary Search Tree (InvoiceBST) | `feature/bst` | `src/bst.cpp` |
| 6 | Hala Mohamed | 200069184 | InvoiceManager Part B (payments, receipts, suppliers, reports) | `feature/manager-services` | `src/invoice_manager_services.cpp` |

Each member also wrote the tests for their own part. Everyone worked on their own branch and
opened a pull request to `main`. Mostafa reviewed and merged the pull requests.

## Data structures used

| Structure | What we use it for | Why |
|---|---|---|
| Stack (LIFO) | Undo | The last change is the first one to undo. We save a full copy of the invoice before each edit, payment or delete. |
| Queue (FIFO) | Unpaid invoices | The oldest unpaid invoice is paid first. A partly paid invoice goes to the back of the queue. |
| Singly Linked List | Supplier records | The list grows and shrinks as suppliers are added or removed. Going through it in order is enough. |
| BST (key = invoice ID) | Storing and searching invoices by ID | Search by ID, and an inorder traversal gives the invoices sorted by ID. |
| Merge Sort | Report 4: invoices sorted by remaining balance | O(n log n) in all cases, and it is stable, so invoices with the same balance keep their ID order. |

## Project structure

```
GarmentFactorySystem/
├── include/
│   ├── bst.h
│   ├── invoice_manager.h
│   ├── linkedlist.h
│   ├── models.h
│   ├── queue.h
│   ├── sorting.h
│   └── stack.h
├── src/
│   ├── bst.cpp
│   ├── invoice_manager.cpp
│   ├── invoice_manager_services.cpp
│   ├── linkedlist.cpp
│   ├── main.cpp
│   ├── queue.cpp
│   ├── sorting.cpp
│   └── stack.cpp
├── tests/
│   ├── TEST_CASES.md
│   ├── test_utils.h
│   ├── bst_tests.cpp
│   ├── integration_tests.cpp
│   ├── linkedlist_tests.cpp
│   ├── manager_services_tests.cpp
│   ├── queue_tests.cpp
│   ├── sorting_tests.cpp
│   └── stack_tests.cpp
├── docs/
│   ├── REPORT_OUTLINE.md
│   ├── SUBMISSION.md
│   └── screenshots/
├── .github/
│   └── workflows/
│       └── cpp-tests.yml
├── .gitignore
└── README.md
```

`InvoiceManager` is one class split over two files: Part A is in `invoice_manager.cpp`
and Part B is in `invoice_manager_services.cpp`.

## How to build and run

You need a C++11 compiler, for example g++. From the project folder:

```bash
g++ -std=c++11 -Wall -Wextra src/*.cpp -o invoice_desk
```

Run on Windows:

```bash
invoice_desk.exe
```

Run on Linux:

```bash
./invoice_desk
```

In an IDE (Code::Blocks, Visual Studio or CLion), add all files from `src/` and `include/`
to the project. No extra include settings are needed.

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

Reports:

1. Summary: counts for every structure, total sales, total purchases, receivables and payables.
2. All invoices sorted by ID (BST inorder).
3. Tree traversals (BST preorder and postorder).
4. Invoices ranked by remaining balance (Merge Sort).

## How the program works

1. **Add:** the program checks the invoice first. The ID must look like `INV-001` and must be new.
   The date must be a real date in `YYYY-MM-DD` form. The paid amount must be between 0 and the total.
   A purchase invoice needs a registered supplier. Then `remaining = total - paid`, the invoice goes
   into the BST, and if it is unpaid its ID goes into the Queue.
2. **Edit:** this is for fixing mistakes, not for paying. The menu shows the old and new values and asks
   you to confirm. The same checks as Add are used. The old copy goes to the Stack first, and the Queue
   is updated. An edit that changes nothing is rejected.
   Changing the paid amount here does not make a receipt.
3. **Pay (menu 8):** pays the oldest invoice in the Queue. A partial payment moves it to the back of the
   Queue. A full payment removes it. A receipt is shown after each payment.
4. **Delete:** only for fully paid invoices. The old copy goes to the Stack, so the delete can be undone.
5. **Undo:** brings back the newest saved copy from the Stack. An unpaid invoice goes back to the end of
   the Queue. A paid invoice stays out of the Queue.

### Main rules

Some test names and rows in `tests/TEST_CASES.md` use these labels.

- Money is rounded to 2 decimal places. A balance smaller than 0.005 counts as 0 (paid).
- Invoice IDs go from `INV-001` to `INV-999` and are unique for both purchase and sales invoices.
- A supplier cannot be removed while an invoice or a saved Undo copy still uses it.
- If an operation fails, nothing changes: the BST, the Queue order, the Stack and the last receipt stay
  the same.
- **D3 / F5 (Undo and the Queue):** Undo puts an unpaid invoice at the back of the Queue, even if it was
  somewhere else before. Other invoices keep their order.
  For example: B, C, A, D → undo A → B, C, D, A.
- **D4 (cash change):** a cash payment can be more than the balance. Only the balance is used and the rest
  is change. For a sales invoice the factory gives the change back to the customer. For a purchase
  invoice the supplier gives the change back to the factory. An electronic payment cannot be more than
  the balance.
- **D5 (fixing the paid amount):** editing the paid amount is a correction, not a payment. The program
  checks `0 ≤ paid ≤ total`, recalculates the remaining amount, and does not create a receipt.

## Big-O summary

| Operation | Complexity |
|---|---|
| Stack push / pop / peek / size | O(1) |
| Queue enqueue / dequeue / front / size | O(1) |
| Supplier insert / remove / search / display | O(s) |
| BST insert / search / remove | O(h): O(log n) for random IDs, **O(n) for our sequential IDs** (see Limitations) |
| BST inorder / preorder / postorder / toArray | O(n) |
| Queue update after an edit | O(p) |
| Queue update during Undo | O(p) |
| View pending invoices | O(p · h) |
| Check before removing a supplier (invoices + Undo copies) | O(n + u) |
| Merge Sort (Report 4) | O(n log n) time, O(n) extra memory |

n = invoices, p = pending invoices, s = suppliers, u = Undo copies, h = tree height.

## Limitations

- **The BST turns into a chain.** IDs are added in order (`INV-001`, `INV-002`, ...), so every new
  invoice goes to the right. The height becomes n and search becomes O(n). A balanced tree such as AVL
  would keep it O(log n).
- Data is only kept in memory. It is lost when the program closes.
- Undo puts an unpaid invoice at the back of the Queue, not at its old position.

## Demo scenarios

**Scenario 1: fixing a purchase with Undo (Linked List + BST + Stack + Queue)**
1. Suppliers → add `SUP-01, Cairo Cotton Co., 01001234567`.
2. Add `INV-001`, PURCHASE, `SUP-01`, `2026-11-20`, total 12000, paid 5000 → remaining 7000, pending.
3. Edit `INV-001`: total 15000 by mistake → remaining 10000.
4. Undo → total 12000, remaining 7000 again.
5. Try to remove `SUP-01` → rejected (an invoice uses it).

**Scenario 2: collecting payments (Queue + Stack + Merge Sort)**
1. Add `INV-002` SALES `CUST-01` total 20000 paid 15000, then `INV-003` SALES `CUST-02` total 8000 paid 0.
2. View pending → `INV-001`, `INV-002`, `INV-003` (oldest first).
3. Process next → cash 2000 on `INV-001` → balance 5000, moves to the back.
4. Process next → electronic 6000 on `INV-002` (balance 5000) → rejected, nothing changes.
5. Process next → cash 6000 on `INV-002` → applied 5000, change 1000, paid, leaves the queue.
6. Reports → 4 (balances sorted by Merge Sort) and 3 (preorder and postorder).
7. Delete `INV-002` (paid) → Undo → it is back.

## Tests

Each test file has one owner. The tests use a small `CHECK(condition, "name")` helper from
`tests/test_utils.h`. Every test case has an ID (for example `ST-01`) that appears in its CHECK names.
The full table with input, expected result, actual result and outcome is in
[`tests/TEST_CASES.md`](tests/TEST_CASES.md).

| File | Owner | Module | Case IDs |
|---|---|---|---|
| `stack_tests.cpp` | Wadaa Mahmoud | Stack | ST-01 … ST-07 |
| `sorting_tests.cpp` | Wadaa Mahmoud | Merge Sort | SO-01 … SO-10 |
| `queue_tests.cpp` | Mohamed Adel | Queue | QU-01 … QU-08 |
| `linkedlist_tests.cpp` | Dmianah Amgad | SupplierList | LL-01 … LL-11 |
| `bst_tests.cpp` | Mohra Adel | InvoiceBST | BS-01 … BS-15 |
| `integration_tests.cpp` | Mostafa Mohamed | InvoiceManager Part A | IM-01…17, IM-28, IM-36…38, IM-42…44, IM-49…51, IM-53 (28) |
| `manager_services_tests.cpp` | Hala Mohamed | InvoiceManager Part B | IM-18…27, IM-29…35, IM-39…41, IM-45…48, IM-52, IM-54, IM-55 (27) |

What the tests cover:

- **Stack:** empty pop/peek, one item, LIFO order, saved copies stay unchanged, 999 pushes with partial pops.
- **Merge Sort:** 0 and 1 items, largest balance first, already sorted and reversed input, stable order
  for equal balances, odd and even sizes, 999 items.
- **Queue:** empty dequeue/front, one item, FIFO order, refill after empty, rotation, 999 enqueues.
- **Linked List:** empty list, size/isEmpty, duplicate ID, missing ID, remove head / middle / tail / only item.
- **BST:** missing and duplicate IDs, one-node tree, remove leaf / one child / two children / root,
  toArray, inorder / preorder / postorder, the chain made by sequential IDs.
- **Part A:** add checks and ID format, search, edit and paid-amount fix, delete, Undo, and the Queue
  after these.
- **Part B:** cash and electronic payments, receipts, nothing changes after a failed payment, suppliers
  and Undo copies, pending view, the four reports.

The manual console tests UI-01 … UI-09 for the main menu are also in `tests/TEST_CASES.md`.

Each test file is compiled on its own. Run these commands from the project folder. The two manager
test files need both manager parts, because `InvoiceManager` is one class split over two `.cpp` files.

```bash
g++ -std=c++11 -Wall -Wextra tests/stack_tests.cpp      src/stack.cpp      -o stack_tests      && ./stack_tests
g++ -std=c++11 -Wall -Wextra tests/sorting_tests.cpp    src/sorting.cpp    -o sorting_tests    && ./sorting_tests
g++ -std=c++11 -Wall -Wextra tests/queue_tests.cpp      src/queue.cpp      -o queue_tests      && ./queue_tests
g++ -std=c++11 -Wall -Wextra tests/linkedlist_tests.cpp src/linkedlist.cpp -o linkedlist_tests && ./linkedlist_tests
g++ -std=c++11 -Wall -Wextra tests/bst_tests.cpp        src/bst.cpp        -o bst_tests        && ./bst_tests

MANAGER="src/invoice_manager.cpp src/invoice_manager_services.cpp src/sorting.cpp src/stack.cpp src/queue.cpp src/linkedlist.cpp src/bst.cpp"
g++ -std=c++11 -Wall -Wextra tests/integration_tests.cpp      $MANAGER -o integration_tests      && ./integration_tests
g++ -std=c++11 -Wall -Wextra tests/manager_services_tests.cpp $MANAGER -o manager_services_tests && ./manager_services_tests
```

On Windows (cmd), write out the file list instead of using `$MANAGER`, and run `stack_tests.exe`
instead of `./stack_tests`. A test program exits with code 0 only if every CHECK passed.

GitHub Actions also builds the program and runs all seven test files for every pull request and
every push to `main` (`.github/workflows/cpp-tests.yml`).

## Acknowledgements

AI assistance (Claude) was used for planning, interface design and review. Every member wrote,
tested and can explain their own module. _TODO: adjust this statement to the university policy._
