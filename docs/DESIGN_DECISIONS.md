# Design Decisions

Authority: the official **Project Details.pdf** (course project guidelines) comes first. The team guide
(`CS 212 Project.pdf`) is supplementary.
Status key: ✅ approved by the team · ⏳ open.
All decisions below are **final**; change one only after a team meeting.

## A. API conventions ✅

| # | Decision |
|---|---|
| A1 | Operations that can fail return `bool` (`pop`, `peek`, `dequeue`, `front`, `search`, `remove`, `insert` of BST/List, every manager action). |
| A2 | `push` and `enqueue` return `void`. Array versions must therefore **grow** when full (they cannot report "full"). |
| A3 | Read-only methods are `const`. `size()` returns `int`. IDs are passed as `const string&`. |
| A4 | Copy constructor and `operator=` are `= delete` in every structure that owns memory. |
| A5 | `findInvoice` / `findSupplier` / `nextPendingInvoice` return a copy; **not found → ID is `""`**. |
| A6 | Supplier operations are reached through `InvoiceManager` (main.cpp talks only to the manager). |
| A7 | Every manager action stores a user-facing result in `lastMessage` (`getLastMessage()`). |
| A8 | `InvoiceBST::size()` and `InvoiceBST::toArray()` give the manager a sorted copy of all invoices. |
| A9 | `models.h` holds the type constants and the shared print helpers. |
| A10 | **Data Structure convention:** All manually implemented Data Structures (`Queue`, `Stack`, `SupplierList`, and `InvoiceBST`) use `struct` instead of `class`, as agreed by the team. Explicit `public:` and `private:` access sections must be preserved. Internal nodes, pointers, and implementation details must remain private. Any forward declaration must consistently use `struct`. |

## B. Business rules ✅

| # | Rule |
|---|---|
| B1 | Money: round to 2 decimals; `|x| < MONEY_EPS (0.005)` counts as 0. "Paid" = remaining counts as 0. |
| B2 | Invoice IDs: `INV-` + exactly 3 digits (`INV-001`…`INV-999`), unique across PURCHASE and SALES. |
| B3 | A PURCHASE invoice needs a registered supplier. |
| B4 | Edit: the full old copy goes to the Stack **before** modifying; no-op edits are rejected (no undo record). |
| B5 | Queue = exactly the unpaid invoices, no duplicate IDs (R-QUEUE in `invoice_manager.h`; helpers in section G). |
| B6 | Course algorithm: **Merge Sort** by remaining balance, in its own module (`sorting.h/.cpp`), not inside InvoiceManager. |
| B7 | Invoice deletion is a menu feature; allowed **only for Paid invoices**; undoable. |
| B8 | A supplier cannot be deleted while an invoice **or an Undo snapshot** references it. |
| B9 | Atomicity (R-ATOMIC): validate first, push the snapshot, then modify; if a later step fails, restore the BST, the Queue (same order), the Stack (pop that snapshot) and lastReceipt. |

## C. Payments (C7) ✅

| # | Rule |
|---|---|
| C1 | A payment applies to the invoice at the **front** of the Queue (oldest pending). |
| C2 | Amount ≤ 0 → rejected (cash and electronic). |
| C3 | Electronic amount > balance → rejected. |
| C4 | Cash amount > balance → applied = balance, change = amount − balance. |
| C5 | Fully paid → leaves the Queue. Partially paid → moves to the **rear** of the Queue. |
| C6 | Atomic: on any failure the BST, Queue order, Stack and last receipt are exactly as before, and **no undo record remains**. |
| C7 | A successful payment leaves one undo record (the full invoice before payment) and fills `lastReceipt`. |

## D. Finalized decisions D1–D8 ✅

| # | Decision | Where it is enforced |
|---|---|---|
| D1 | **PaymentReceipt.** Records amountReceived, amountApplied, changeReturned, balance before/after and fullyPaid. Only the **latest** receipt is kept (`getLastReceipt()`); no payment history. `Invoice` is unchanged; "Paid" is derived from the balance. | `models.h`, `invoice_manager.h` |
| D2 | **Payment function** `bool processPendingInvoice(double amount, PaymentMethod method)`. Other public interfaces are unchanged. | `invoice_manager.h` |
| D3 | **Undo and queue position.** Undo of a successful operation puts an unpaid invoice at the **rear** of the Queue, even if its ID was elsewhere in it (exact steps: F5) (the Stack stays `Stack<Invoice>`). **Atomic rollback** after a failed operation restores the **exact** Queue order, Stack, BST and lastReceipt. | `invoice_manager.h` R-UNDO / R-ATOMIC |
| D4 | **Cash change for both types.** Cash overpayment is allowed for SALES and PURCHASE; electronic overpayment is rejected. `amountApplied ≤ balance`, `changeReturned = amountReceived − amountApplied`. SALES: the factory returns the change to the **customer**. PURCHASE: the **supplier** returns the change to the **factory**. | `models.h`, `invoice_manager.h` |
| D5 | **paidAmount correction through Edit (with safeguards).** It is an administrative correction, not a payment. The manager validates `0 ≤ paid ≤ total` and recalculates the remaining amount. main.cpp **shows old → new values and asks for confirmation**. The full old snapshot is pushed to Undo before modifying. Queue membership is synced. The correction is atomic, and **no receipt is created and lastReceipt is untouched**. A failed correction changes nothing (data structures and Undo). | `main.cpp` (confirmation), `invoice_manager.h` (editInvoice) |
| D6 | **Four reports**, checked against the official guide (see table E). | `main.cpp`, `invoice_manager.h` |
| D7 | **Merge Sort** by remaining balance, **largest first**, **stable** on ties; separate `sorting.h/.cpp`; to be implemented by the team. | `sorting.h` |
| D8 | **Folder structure** stays `include/ src/ tests/ docs/`. The official layout is "Recommended", not mandatory. | — |

## G. Shared Queue helpers ✅ (final, approved)

Both are private helpers of `InvoiceManager`; ownership is unchanged; no public API changed.

| Helper | Owner / file | Approved behavior |
|---|---|---|
| `syncPending(const Invoice& inv)` | Mostafa · `src/invoice_manager.cpp` | unpaid + absent → enqueue at the **rear** · unpaid + present → **leave it in its current position** · paid + present → **remove** it · paid + absent → do nothing. Never changes the relative order of other entries. Never used to move a present (partially paid) invoice to the rear. |
| `moveToFront(const string& invoiceID)` | Hala · `src/invoice_manager_services.cpp` | present → remove it from its position and put it at the **front**, others keep their relative order · absent → **do nothing** (never inserts). Never creates duplicate IDs. It only repositions; it is not an enqueue or recovery operation. |

How the operations use them:

| Operation | Queue effect | Who does it |
|---|---|---|
| Add / Edit / Delete | membership synced | `syncPending` |
| Successful **partial** payment | still-unpaid invoice moved to the **rear** (it is at the front: dequeue, then enqueue) | payment workflow (`processPendingInvoice`), **not** `syncPending` |
| Successful **full** payment | paid invoice removed | payment workflow (may call `syncPending`, which removes paid + present) |
| **Failed** payment | exact original Queue order and state restored, no partial mutation | payment workflow; because `moveToFront` never inserts, an already-dequeued ID is enqueued first and then moved to the front, or the Queue is not changed until every step that can fail has succeeded |
| **Undo** | ID removed if present, then unpaid → **rear**, paid → kept out; others keep their order (D3, F5) | `undoLastCorrection` (Mostafa): `removeFromPending`, then `syncPending` |

## E. Reports vs. the official guide (D6 check)

The official guide does not name report fields. Each report shows something the guide requires; nothing
the guide requires is missing.

| Report | Content | Official source |
|---|---|---|
| 1 Summary & status | count of invoices / pending / suppliers / undo records, latest undo ID, empty-state messages; total sales, total purchases, receivables, payables | §04 "current count/size and empty-state information"; team guide p.27 "outstanding balances" |
| 2 Sorted by ID | BST inorder | R5 "inorder traversal"; §11 "BST search and traversal" |
| 3 Tree traversals | BST preorder **and** postorder | R5 "preorder or postorder" (both shown) |
| 4 Outstanding balances | all invoices ranked by Merge Sort, largest balance first | R6; §09 "show searching/sorting output"; §11 demo |

Not a report but also required: **search** (menu 2, BST search) and the **algorithm explanation** (report section 8 and `sorting.h`).

## F. Administration

| # | Item | Status |
|---|---|---|
| F1 | All six members are in the **same practical section**. | ✅ confirmed (write the section number in README and the report) |
| F2 | Repository is **private during development** and made **public before submission**, after checking for secrets and sensitive data (see `docs/SUBMISSION.md`). | ✅ |
| F3 | Member names and module ownership, including Sorting. | ✅ final; see `docs/MODULES.md` and `docs/GIT_WORKFLOW.md` |
| F4 | Idea #66 registration/approval and the required AI-use acknowledgement. | ⏳ the team will ask the instructor |
| F5 | **Undo and the Queue (approved).** When Undo restores a snapshot: 1) restore the invoice in the BST; 2) remove its ID from the Queue if present; 3) unpaid → enqueue at the **rear**; 4) paid → keep it out of the Queue; 5) other entries keep their relative order; 6) atomic: on any failure restore the exact original BST, Queue order, Stack and lastReceipt. An undone unpaid invoice therefore always returns to the rear, even if its ID was elsewhere in the Queue (B,C,A,D → undo A → B,C,D,A). `syncPending` is unchanged: Undo removes the target first, then calls it (or an equivalent safe implementation). | ✅ approved; satisfies D3 |
| F6 | **Gregorian date validation (proposed by PR #21).** Add and Edit require `YYYY-MM-DD` and a valid Gregorian calendar date, with year `0001`–`9999`, correct month lengths, and leap-year rules (divisible by 4, except century years not divisible by 400). Rejection message: "use a valid Gregorian date in YYYY-MM-DD format". This replaces the earlier month/day range-only rule. Tests: IM-07, IM-53. | ⏳ team and instructor approval not yet recorded |

## H. BST toArray — H1 clarification ✅

| # | Decision |
|---|---|
| H1 | If `capacity <= 0`, `toArray` copies nothing, leaves `arr` untouched, and returns `0`. |
