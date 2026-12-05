# Invoice Processing Desk — Children's Garment Factory

**CS212 Data Structures — Project #66**
Faculty of Information Technology, MUST

This is a C++ console program for a children's garment factory. It keeps track of
purchase and sales invoices, payments, suppliers and unpaid balances.

We wrote all the data structures ourselves (Stack, Queue, Singly Linked List and BST)
and the Merge Sort algorithm. The program does not use any STL containers.

## Team

Practical section: **7205**

| # | Name | University ID | Responsibility | Main files |
|---|---|---|---|---|
| 1 | Mostafa Mohamed (Team Leader) | 200071986 | InvoiceManager Part A (add, edit, delete, Undo), main menu, integration tests | `src/invoice_manager.cpp`, `src/main.cpp`, `include/models.h` |
| 2 | Wadaa Mahmoud | 200072058 | Stack and Merge Sort | `src/stack.cpp`, `src/sorting.cpp` |
| 3 | Mohamed Adel | 200077520 | Queue | `src/queue.cpp` |
| 4 | Dmianah Amgad | 200072057 | Singly Linked List (SupplierList) | `src/linkedlist.cpp` |
| 5 | Mohra Adel | 200068618 | Binary Search Tree (InvoiceBST) | `src/bst.cpp` |
| 6 | Hala Mohamed | 200069184 | InvoiceManager Part B (payments, receipts, suppliers, reports) | `src/invoice_manager_services.cpp` |

Each member also wrote the tests for their own part (see [Tests](#tests)).

## Data structures used

| Structure | Used for | Why |
|---|---|---|
| Stack (LIFO) | Undo | The last change is undone first. A full copy of the invoice is saved before each edit, payment or delete. |
| Queue (FIFO) | Unpaid invoices | The oldest unpaid invoice is paid first. A partly paid invoice goes to the back. |
| Singly Linked List | Suppliers | Suppliers are added and removed often, and we only need to go through them in order. |
| BST (key = invoice ID) | Storing and searching invoices | Search by ID. Inorder traversal gives the invoices sorted by ID. |
| Merge Sort | Report 4 (sort by remaining balance) | O(n log n) in every case, and stable: equal balances keep their ID order. |

The Stack and the Queue are built from linked nodes, not arrays, so they have no fixed size. A new
node is created with `new` for every push or enqueue and freed with `delete`.

The Stack, Queue, Linked List and BST cannot be copied: their copy constructor and `operator=` are
deleted. This stops two objects from sharing the same nodes and deleting them twice.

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

How the modules are connected:

```
main.cpp (menu and input)
   |
   v
InvoiceManager (Part A + Part B)
   |-- Stack          Undo copies
   |-- Queue          IDs of unpaid invoices
   |-- SupplierList   suppliers
   |-- InvoiceBST     all invoices
   '-- Merge Sort     Report 4
```

`main.cpp` only talks to `InvoiceManager`. The four data structures and Merge Sort use the shared
types in `models.h` (`Invoice`, `Supplier`, `PaymentReceipt`) and do not depend on one another.

## How to build and run

You need a C++11 compiler such as g++. Open a terminal in the project folder.

Basic build:

```bash
g++ -std=c++11 src/*.cpp -o invoice_desk
```

Strict build (optional, this is close to what GitHub Actions uses):

```bash
g++ -std=c++11 -Wall -Wextra -pedantic -Werror src/*.cpp -o invoice_desk
```

On Windows, g++ creates `invoice_desk.exe`. Run it with:

```bash
invoice_desk.exe
```

On Linux, run it with:

```bash
./invoice_desk
```

## Menu options

1. **Add new invoice:** the ID must look like `INV-001` and be new, the date must be a real
   `YYYY-MM-DD` date, and the paid amount must be between 0 and the total. A purchase invoice needs a
   registered supplier. The invoice goes into the BST, and if it is not fully paid, into the Queue.
2. **Search invoice by ID:** finds the invoice in the BST and shows it.
3. **Edit invoice:** fixes a mistake in an invoice (not a payment). It shows the changes and asks you to
   confirm. The same checks as Add are used, the old copy is saved on the Stack, and the Queue is
   updated. An edit that changes nothing is rejected.
4. **Delete invoice:** only for fully paid invoices. The old copy is saved on the Stack.
5. **Undo last change:** brings back the newest copy from the Stack (edit, payment or delete).
6. **Manage suppliers:** add, remove, search and display suppliers (Linked List).
7. **View pending invoices:** shows the Queue, oldest first.
8. **Process next pending invoice:** pays the invoice at the front of the Queue, in cash or
   electronically. A partial payment moves it to the back; a full payment removes it. A receipt is shown.
9. **Reports:**
   1. Summary: counts for every structure, total sales, total purchases, receivables and payables.
   2. All invoices sorted by ID (BST inorder).
   3. Tree traversals (BST preorder and postorder).
   4. Invoices ranked by remaining balance (Merge Sort).
0. **Exit**

### Main rules

These are the design decisions we agreed on. Some test names and rows in `tests/TEST_CASES.md` use
the labels below.

- Money is rounded to 2 decimal places. A balance smaller than 0.005 counts as 0 (paid).
- Invoice IDs go from `INV-001` to `INV-999` and are unique for both purchase and sales invoices.
- Dates must be real calendar dates in `YYYY-MM-DD` form, with a year from 0001 to 9999. Leap years
  are checked, so `2024-02-29` is accepted but `2026-02-29` is rejected.
- A payment amount must be a number greater than 0. If a payment succeeds, the invoice before the
  payment is saved on the Stack, so the payment can be undone. A rejected payment saves nothing.
- Editing an unpaid invoice keeps it in the same place in the Queue. A partial payment moves an
  invoice to the back, and undoing an operation that restores an unpaid invoice also puts it at the
  back.
- A supplier cannot be removed while an invoice or a saved Undo copy still uses it.
- If an operation fails, nothing changes: the BST, the Queue order, the Stack and the last receipt stay
  the same.
- **D3 / F5 (Undo and the Queue):** Undo puts an unpaid invoice at the back of the Queue, even if it was
  somewhere else before. Other invoices keep their order. A paid invoice stays out of the Queue.
  For example: B, C, A, D → undo A → B, C, D, A.
- **D4 (cash change):** a cash payment can be more than the balance. Only the balance is used and the rest
  is change. For a sales invoice the factory gives the change back to the customer. For a purchase
  invoice the supplier gives the change back to the factory. An electronic payment that is more than
  the balance is rejected.
- **D5 (fixing the paid amount):** editing the paid amount is a correction, not a payment. The program
  checks `0 ≤ paid ≤ total`, recalculates the remaining amount, and does not create a receipt.

## Example: add an invoice and search for it

Choose `1` and enter:

```
Invoice ID (format INV-001 ... INV-999): INV-001
Type (P = PURCHASE, S = SALES): S
Customer ID: CUST-01
Date (YYYY-MM-DD): 2026-12-01
Total amount (EGP): 8000
Paid amount  (EGP): 3000
  [OK] Invoice INV-001 added (pending, remaining 5000.00 EGP).
```

Then choose `2` and search for it:

```
Invoice ID: INV-001

  Invoice ID : INV-001
  Type       : SALES
  Party ID   : CUST-01
  Date       : 2026-12-01
  Total      : 8000.00 EGP
  Paid       : 3000.00 EGP
  Remaining  : 5000.00 EGP
```

## Big-O summary

| Operation | Complexity |
|---|---|
| Stack push / pop / peek / size | O(1) |
| Queue enqueue / dequeue / front / size | O(1) |
| Supplier insert / remove / search / display | O(s) |
| BST insert / search / remove | O(h) |
| BST inorder / preorder / postorder / toArray | O(n) |
| Queue update after an edit or Undo | O(p) |
| View pending invoices | O(p · h) |
| Check before removing a supplier | O(n + u) |
| Merge Sort (Report 4) | O(n log n) time, O(n) extra memory |

n = invoices, p = pending invoices, s = suppliers, u = Undo copies, h = tree height.

The BST is not balanced. With random IDs h is about log n, but our IDs are added in order
(`INV-001`, `INV-002`, ...), so every new invoice goes to the right and the tree becomes a chain:
h = n and search is O(n). A balanced tree such as AVL would keep it O(log n).

## Limitations

- All data is stored in memory while the program is running. Nothing is saved to a file, so all
  invoices and suppliers are lost when the program closes.
- Only the last payment receipt is kept. There is no payment history, so older receipts cannot be
  shown again.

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
