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
| Merge Sort | Report 4 (sort by remaining balance) | It is stable: invoices with equal balances keep their ID order. |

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
│   ├── ui/                   (input files for the console tests UI-01 to UI-11)
│   ├── bst_tests.cpp
│   ├── integration_tests.cpp
│   ├── linkedlist_tests.cpp
│   ├── manager_services_tests.cpp
│   ├── queue_tests.cpp
│   ├── sorting_tests.cpp
│   └── stack_tests.cpp
├── docs/
│   ├── project_report.docx   (final report, Word)
│   ├── project_report.pdf    (final report, PDF)
│   ├── REPORT_OUTLINE.md
│   ├── SUBMISSION.md
│   └── screenshots/
├── .github/workflows/cpp-tests.yml   (GitHub Actions: build and run all tests)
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

## How to Run

You need Git and a C++11 compiler such as g++.

1. Download the project from GitHub:

   ```bash
   git clone https://github.com/mb2270802-collab/GarmentFactorySystem.git
   ```

2. Go into the project folder:

   ```bash
   cd GarmentFactorySystem
   ```

3. Build the program:

   ```bash
   g++ -std=c++11 -Wall -Wextra -pedantic -Werror src/*.cpp -o invoice_desk
   ```

4. Run the program.

   On Windows (Command Prompt):

   ```bash
   invoice_desk.exe
   ```

   On Windows (PowerShell):

   ```bash
   .\invoice_desk.exe
   ```

   On Linux:

   ```bash
   ./invoice_desk
   ```

The main menu appears. Type the number of an option and press Enter.

## Menu options

1. **Add new invoice:** the ID must look like `INV-001` and be new, the date must be a real
   `YYYY-MM-DD` date, and the paid amount must be between 0 and the total. A purchase invoice needs a
   registered supplier. The invoice goes into the BST, and if it is not fully paid, into the Queue.
2. **Search invoice by ID:** finds the invoice in the BST and shows it.
3. **Edit invoice:** fixes a mistake in an invoice (not a payment). It shows the changes and asks you to
   confirm. The same checks as Add are used, the old copy is saved on the Stack, and the Queue is
   updated. If nothing was changed, nothing is saved.
4. **Delete invoice:** only for fully paid invoices. An unpaid invoice is refused before the program asks
   for confirmation. The old copy is saved on the Stack.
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

### System rules

- Money is rounded to 2 decimal places. A balance smaller than 0.005 counts as 0 (paid).
- Invoice IDs go from `INV-001` to `INV-999` and are unique for both purchase and sales invoices.
- The ID of a deleted invoice cannot be used for a new invoice while Undo can still bring the deleted
  invoice back. This keeps every saved Undo copy valid.
- Dates must be real calendar dates in `YYYY-MM-DD` form, with a year from 0001 to 9999. Leap years
  are checked, so `2024-02-29` is accepted but `2026-02-29` is rejected.
- A total or a payment cannot be more than 1000000000.00 EGP. A payment amount must be greater than 0.
- Cash can be more than the balance. Only the balance is used and the rest is returned as change: to
  the customer for a sales invoice, or by the supplier to the factory for a purchase invoice.
- An electronic payment cannot be more than the balance. If it is, the payment is rejected.
- Each successful edit, payment or delete saves a copy of the old invoice on the Stack, so it can be
  undone. A rejected operation saves nothing.
- Editing an unpaid invoice keeps it in the same place in the Queue.
- A partial payment moves the invoice to the back of the Queue. A full payment removes it.
- Undo after an edit restores the invoice to its old place in the Queue.
- Undo after a payment (partial or full) restores the invoice at the back of the Queue. The other invoices keep
  their order, and a paid invoice stays out of the Queue. For example: B, C, A, D → undo the payment
  for A → B, C, D, A.
- Editing the paid amount is a correction, not a payment. The program checks `0 ≤ paid ≤ total`,
  recalculates the remaining amount, and does not create a receipt.
- A supplier cannot be removed while an invoice or a saved Undo copy still uses it.
- If an operation fails, nothing changes: the BST, the Queue order, the Stack and the last receipt stay
  the same.

## Example 1: add an invoice and search for it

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

## Example 2: pay in cash and undo the payment

Continue with `INV-001` from Example 1. Choose `8`, then pay 6000 in cash:

```
Payment method (C = CASH, E = ELECTRONIC): C
Amount (EGP): 6000
  [OK] Payment accepted. Invoice fully paid.

Receipt:
  Invoice ID      : INV-001
  Method          : CASH
  Amount received : 6000.00 EGP
  Amount applied  : 5000.00 EGP
  Change returned : 1000.00 EGP
  Balance before  : 5000.00 EGP
  Balance after   : 0.00 EGP
  Status          : PAID (removed from queue)
```

Choose `5` to undo the payment, then `7` to see that the invoice is back in the Queue:

```
  [OK] Undo: invoice INV-001 restored (remaining 5000.00 EGP).

Next to process: INV-001
ID        Type      Party            Total        Paid   Remaining  Date
--------------------------------------------------------------------------------
INV-001   SALES     CUST-01        8000.00     3000.00     5000.00  2026-12-01
```

## Limitations

- All data is stored in memory while the program is running. Nothing is saved to a file, so all
  invoices, suppliers and Undo history are lost when the program closes.
- The BST is not balanced. Invoice IDs are usually added in increasing order, which makes the tree a
  chain, so search, insert and delete can take O(n) time.
- Only the last payment receipt is kept. There is no payment history, so older receipts cannot be
  shown again.
- Undo has no redo, and the Undo history has no size limit.
- Finding or removing an invoice in the middle of the Queue goes through the whole Queue, which takes
  O(p) time for p pending invoices.
- Customers are not registered. A sales invoice accepts any customer ID that is not empty.

## Tests

Test cases for the data structures and system features, the commands to build and run them, and the
results of the latest run are in [`tests/TEST_CASES.md`](tests/TEST_CASES.md).
