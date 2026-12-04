# Modules, Owners and Dependencies

Final team ownership (approved). Every source file has exactly **one** owner.

## Dependency map

```
main.cpp  (console menu, input validation of numbers/choices)          Mostafa
   │  talks only to
   ▼
InvoiceManager  (one class, one header, two .cpp files)
   ├─ Part A  src/invoice_manager.cpp           invoices, validation, Undo    Mostafa
   └─ Part B  src/invoice_manager_services.cpp  payments, suppliers, reports  Hala
   │  both parts use only public functions of
   ├── Stack         (undo snapshots, LIFO)                Wadaa
   ├── Queue         (pending invoice IDs, FIFO)           Mohamed
   ├── InvoiceBST    (all invoices, key = invoiceID)       Mohra
   ├── SupplierList  (suppliers, singly linked)            Dmianah
   └── sorting       (Merge Sort by remaining balance)     Wadaa

All modules include models.h (Invoice, Supplier, PaymentMethod, PaymentReceipt, constants, print helpers).
```

The four data structures and `sorting` do **not** depend on each other, so they can be built in parallel.
Both manager parts can be written against the headers from day one, but they can only be **tested** once the
structures they call are merged.

## Owners and modules

| # | Member | Module(s) | Files the member changes | Functions to implement | Depends on | Tests (case IDs) |
|---|---|---|---|---|---|---|
| 1 | **Mostafa Mohamed** (Team Leader) | InvoiceManager **Part A**; console; integration | `src/invoice_manager.cpp`, `src/main.cpp`, `tests/integration_tests.cpp`, `include/models.h`, **public** sections of all headers, README and `docs/` | constructor, addInvoice, findInvoice, editInvoice, deleteInvoice, undoLastCorrection + shared helpers validate, isValidInvoiceID, roundMoney, isPaid, isPending, removeFromPending, syncPending (13) | all modules; Part B for moveToFront / undoHistoryUsesSupplier | IM-01…17, IM-28, IM-36…38, IM-42…44, IM-49…51, IM-53; UI-01…09 |
| 2 | **Wadaa Mahmoud** | Stack **+** Merge Sort | `src/stack.cpp`, private section of `include/stack.h`, `tests/stack_tests.cpp`; `src/sorting.cpp`, `tests/sorting_tests.cpp` | Stack: constructor, destructor, push, pop, peek, isEmpty, size (7). Sorting: mergeSortByRemaining + static merge helper (1) | models.h | ST-01…07, SO-01…10 |
| 3 | **Mohamed Adel** | Queue | `src/queue.cpp`, private section of `include/queue.h`, `tests/queue_tests.cpp` | constructor, destructor, enqueue, dequeue, front, isEmpty, size (7) | models.h | QU-01…08 |
| 4 | **Dmianah Amgad** | Singly Linked List / SupplierList | `src/linkedlist.cpp`, private section of `include/linkedlist.h`, `tests/linkedlist_tests.cpp` | constructor, destructor, insert, remove, search, display, size, isEmpty (8) | models.h | LL-01…11 |
| 5 | **Mohra Adel** | Binary Search Tree / InvoiceBST | `src/bst.cpp`, private section of `include/bst.h`, `tests/bst_tests.cpp` | constructor, destructor, insert, search, remove (3 cases), inorder, preorder, postorder, size, toArray + recursive helpers (10) | models.h | BS-01…15 |
| 6 | **Hala Mohamed** | InvoiceManager **Part B** | `src/invoice_manager_services.cpp`, `tests/manager_services_tests.cpp` | nextPendingInvoice, processPendingInvoice, getLastReceipt, getLastMessage, addSupplier, removeSupplier, findSupplier, displaySuppliers, showPendingInvoices, showReports, showAllInvoices, showInvoicesPreorder, showInvoicesPostorder, showAlgorithmReport + helpers moveToFront, undoHistoryUsesSupplier (16) | all modules; Part A shared helpers | IM-18…27, IM-29…35, IM-39…41, IM-45…48, IM-52 |

The header `include/invoice_manager.h` lists the same split at its top. Hala does not edit the header. If Part B
needs a new private helper, she asks Mostafa, who adds the declaration after team agreement.

## InvoiceManager: working across the two parts

- **One definition per method.** Each method is defined in exactly one of the two `.cpp` files (29 in total:
  constructor + 19 public + 9 private helpers). Defining a method in the other file causes a link error.
- **Shared helpers** can be called from either part but are changed only by their owner. Part A owns
  validate, isValidInvoiceID, roundMoney, isPaid, isPending, removeFromPending and syncPending. Part B owns
  moveToFront and undoHistoryUsesSupplier.
- **Shared state.** `lastMessage` is written by both parts. Part B owns the getter. `lastReceipt` is written
  **only** by `processPendingInvoice` (Part B).
- **Rules both parts follow:** R-QUEUE, R-UNDO and R-ATOMIC in `invoice_manager.h`.
- **Queue helpers (approved):** `syncPending` (Mostafa) and `moveToFront` (Hala) have a final, written
  behavior in `include/invoice_manager.h` and `docs/DESIGN_DECISIONS.md` section G. Moving a partially paid
  invoice to the rear is done by the payment workflow, not by `syncPending`; `moveToFront` never inserts.
  Any later change to either helper needs the other owner's agreement first.

## Rules for everyone

- Change only your own files. The **public** sections of headers and `models.h` change only after team agreement, and only Mostafa makes the change. Other members may change only the **private** section of their own header.
- No STL containers or library sorting. Memory comes from `new` / `delete` only, and every class frees it in its destructor.
- Every function that can fail returns `false` and must never crash.
- Record your test results in **your own table** in `tests/TEST_CASES.md`.
