// =====================================================================
//  invoice_manager.h  -  Connects all data structures (the "brain")
//  OWNERS (two parts, two .cpp files, one header):
//    PART A - Mostafa Mohamed   src/invoice_manager.cpp          feature/leader-invoices
//      constructor, addInvoice, findInvoice, editInvoice, deleteInvoice,
//      undoLastCorrection + shared helpers: validate, isValidInvoiceID,
//      roundMoney, isPaid, isPending, removeFromPending, syncPending
//    PART B - Hala Mohamed      src/invoice_manager_services.cpp feature/manager-services
//      nextPendingInvoice, processPendingInvoice, getLastReceipt,
//      getLastMessage, addSupplier, removeSupplier, findSupplier,
//      displaySuppliers, showPendingInvoices, the four show* reports
//      + helpers: moveToFront, undoHistoryUsesSupplier
//    Each method is defined in exactly ONE file. Helpers may be called from
//    either part but are changed only by their owner. The public section
//    of this header is changed only by Mostafa, after team agreement.
//
//  main.cpp talks ONLY to this class. This class talks to the four
//  data structures and to the sorting module ONLY through their public
//  functions (it never touches their nodes or pointers).
//
//      Stack        -> undo snapshots (FULL old invoice copies)
//      Queue        -> IDs of invoices with remainingAmount > 0 (FIFO)
//      InvoiceBST   -> all invoices (search by ID)
//      SupplierList -> suppliers
//      sorting.h    -> mergeSortByRemaining() for the algorithm report
//
//  RESULT MESSAGES: every action returns bool (true = success) and stores
//  a human-readable text (success or reason of failure) that main.cpp
//  reads with getLastMessage().
//
//  GLOBAL RULES (approved):
//   R-MONEY  Amounts are rounded to 2 decimals; |x| < MONEY_EPS counts as 0
//            (models.h). "Paid" means remainingAmount counts as 0.
//   R-ID     invoiceID = "INV-" + exactly 3 digits (INVOICE_ID_PREFIX /
//            INVOICE_ID_DIGITS in models.h), unique across both types.
//   R-QUEUE  The Queue holds exactly the IDs of invoices that are not Paid,
//            with no duplicate IDs. syncPending(inv) enforces it for ONE
//            invoice (approved behavior, see the helper comments below):
//              unpaid, absent  -> enqueue at the rear
//              unpaid, present -> leave it where it is
//              paid,   present -> remove it
//              paid,   absent  -> do nothing
//            The relative order of all other entries never changes.
//            ("present" / "remove" = rotate the queue size() times, O(p)).
//            Moving a partially paid invoice to the REAR is done by the
//            payment workflow itself, never by syncPending. Undo removes the
//            restored ID first, then calls syncPending (approved F5).
//   R-UNDO   Only SUCCESSFUL edits (including paidAmount corrections),
//            deletions and payments push ONE full copy of the invoice as it
//            was BEFORE the change. Failed operations never push. Adding an
//            invoice is not undoable. The Stack interface stays Stack<Invoice>
//            (approved D3), so Undo cannot know an invoice's old queue
//            position: a restored unpaid invoice always goes to the REAR (F5).
//   R-ATOMIC An operation either completes fully or, if it fails at any step,
//            leaves ALL of these exactly as they were before it started:
//            the BST (every invoice), the Queue (same IDs in the SAME order),
//            the Stack (same size and same snapshots) and lastReceipt.
//            Order for edit / delete / payment: 1) validate everything,
//            2) push the old snapshot (BEFORE modifying, as the team guide
//            and D5 require), 3) modify BST / Queue. If step 3 fails, restore
//            the BST and Queue AND pop that snapshot back off the Stack.
// =====================================================================
#ifndef INVOICE_MANAGER_H
#define INVOICE_MANAGER_H

#include "models.h"
#include "stack.h"
#include "queue.h"
#include "linkedlist.h"
#include "bst.h"

class InvoiceManager {
public:
    InvoiceManager();

    // =============================== INVOICES ===============================

    // Adds a new invoice.
    // Reject (false + message) if:
    //   - invoiceID breaks R-ID, or is already used
    //   - type is not "PURCHASE" or "SALES"
    //   - partyID or date empty; date not a valid Gregorian date in YYYY-MM-DD form (year 0001-9999)
    //   - totalAmount < 0, paidAmount < 0, or paidAmount > totalAmount
    //   - PURCHASE whose partyID is not a registered supplier
    // Then: remaining = total - paid (inv.remainingAmount is ignored),
    //       BST insert, apply R-QUEUE. Not undoable.
    bool addInvoice(const Invoice& inv);

    // Returns a copy of the invoice with this ID.
    // NOT FOUND -> returns an Invoice whose invoiceID is EMPTY ("").
    Invoice findInvoice(const string& invoiceID) const;

    // Administrative data-entry correction of an existing invoice
    // (approved D5). The ID cannot change. main.cpp shows old -> new values
    // and asks for confirmation BEFORE calling this function.
    // Steps: 1) search BST (fail if missing)
    //        2) reject "No changes" if every field is the same
    //        3) validate new values with the addInvoice rules, including
    //           0 <= paidAmount <= totalAmount
    //        4) recompute remaining = total - paid (updated.remainingAmount
    //           is ignored)
    //        5) push the FULL OLD copy to the Stack BEFORE modifying
    //        6) BST remove(id) + insert(corrected)
    //        7) apply R-QUEUE (corrected to Paid -> leaves the queue;
    //           corrected to unpaid and not queued -> rear of the queue)
    //        If 6 or 7 fails: put the old invoice back, restore the Queue,
    //        and pop the snapshot pushed in 5 (R-ATOMIC).
    // A paidAmount correction is NOT a payment: it never creates a
    // PaymentReceipt and never changes lastReceipt. Real payments use
    // processPendingInvoice(). A failed correction changes nothing (R-ATOMIC).
    bool editInvoice(const Invoice& updated);

    // Deletes an invoice (standalone feature, approved).
    // Reject if: not found, or the invoice is NOT Paid ("has outstanding
    //            balance"). A Paid invoice is never in the Queue.
    // Steps: push the FULL copy to the Stack, then BST remove(id); if remove
    // fails, pop that snapshot (R-ATOMIC).
    // Undo puts the invoice back (see undoLastCorrection).
    bool deleteInvoice(const string& invoiceID);

    // ================================ UNDO ==================================

    // Restores the newest snapshot from the Stack (approved F5, satisfies D3):
    //   1) restore the invoice in the BST:
    //        invoice still in the BST -> replace it (edit / payment undo)
    //        invoice not in the BST   -> insert it  (delete undo)
    //      Approved decision 5: if the record came from a DELETE and its ID is
    //      now used by a NEWER invoice, reject: nothing changes, the record
    //      stays on the Stack (see DeleteMarks in the private section).
    //   2) remove its ID from the Queue if it is present (removeFromPending);
    //      the other entries keep their relative order
    //   3) unpaid -> enqueue it at the REAR; paid -> keep it out of the Queue
    //      (after step 2 the ID is absent, so syncPending does exactly this)
    // So an undone unpaid invoice ALWAYS returns to the rear, even if its ID
    // was elsewhere in the Queue (e.g. B,C,A,D -> undo A -> B,C,D,A). Its old
    // position is not restored (documented limitation). syncPending itself is
    // unchanged: on its own it leaves an unpaid+present invoice in place, which
    // is why Undo removes the target first.
    // Undo only inspects the top record (peek) until the BST restore has
    // succeeded, so on any rejection the record simply stays on the Stack.
    // Integrity check BEFORE changing anything: if the snapshot is a PURCHASE
    // whose supplier no longer exists, reject and explain; the record stays
    // on the Stack. (removeSupplier is designed so this cannot happen; the
    // check is a safety net.)
    // Undo is atomic too (R-ATOMIC): if any step fails, the BST, Queue order
    // and Stack stay exactly as they were (the record is never consumed).
    // Undo never changes lastReceipt.
    // Returns false if the Stack is empty ("Nothing to undo").
    bool undoLastCorrection();

    // ============================== PAYMENTS ================================

    // Returns a copy of the invoice at the FRONT of the Queue (next to be
    // processed), without changing anything. Uses Queue::front().
    // Queue empty -> invoiceID is "".
    Invoice nextPendingInvoice() const;

    // Applies ONE payment to the invoice at the FRONT of the Queue
    // (oldest pending invoice, FIFO). Approved C7 + D2 + D4:
    //   - amount <= 0                             -> reject
    //   - ELECTRONIC and amount > balance         -> reject
    //   - CASH and amount > balance               -> applied = balance,
    //                                                change = amount - balance
    //   - otherwise                               -> applied = amount, change = 0
    //   amountApplied NEVER exceeds the balance; changeReturned =
    //   amountReceived - amountApplied. Same rules for SALES and PURCHASE:
    //     SALES    - customer pays the factory; change goes back to the CUSTOMER
    //     PURCHASE - factory pays the supplier; change comes back to the FACTORY
    //   - after applying (handled HERE, by the payment workflow):
    //       Paid      -> removed from the Queue
    //       not Paid  -> moved to the REAR of the Queue (the invoice is at the
    //                    front, so: dequeue it, then enqueue it). syncPending
    //                    must NOT be used for this: it leaves a present
    //                    unpaid invoice where it is.
    //   - after validation: push the FULL OLD copy to the Stack, then update
    //     the BST and the Queue; fill lastReceipt only when everything worked.
    // R-ATOMIC: validate everything BEFORE changing anything. If a step fails
    // after a change: restore the BST copy, restore the EXACT original Queue
    // order, pop the snapshot. A failed attempt leaves no undo record and
    // never changes lastReceipt. Returns false if the Queue is empty.
    // Note: moveToFront only REPOSITIONS an ID that is already in the queue.
    // If the ID was already dequeued, the rollback must enqueue it first and
    // then call moveToFront (queue B,C -> B,C,A -> A,B,C). Alternatively, do
    // not change the Queue until every step that can fail has succeeded.
    bool processPendingInvoice(double amount, PaymentMethod method);

    // Receipt of the latest SUCCESSFUL payment (all zeros / "" before the
    // first one).
    const PaymentReceipt& getLastReceipt() const;

    // Text describing the result of the last action.
    const string& getLastMessage() const;

    // ============================== SUPPLIERS ===============================

    bool addSupplier(const Supplier& s);          // rejects empty fields / duplicate ID

    // Reject if ANY of these reference the supplier (approved):
    //   1) an invoice in the BST (PURCHASE with partyID == supplierID)
    //   2) a PURCHASE snapshot in the Undo Stack (a future Undo could restore
    //      it). Checked with the Stack's public API only: pop every snapshot
    //      into a temporary Stack, inspect, then push them all back in the
    //      original order. O(u). The Stack must be identical afterwards.
    bool removeSupplier(const string& supplierID);

    Supplier findSupplier(const string& supplierID) const; // supplierID "" if not found
    void displaySuppliers() const;

    // ============================ VIEWS / REPORTS ===========================

    // Menu "View pending invoices": prints pending invoices oldest-first,
    // starting with "Next to process: <ID>" (Queue::front). Does not lose
    // or reorder them (dequeue + enqueue size() times). Empty -> message.
    void showPendingInvoices();

    // The four reports (approved D6). The official guide names no report
    // fields; each report exists to show something the official guide
    // requires (source in brackets).
    //
    // REPORT 1 - Summary and system status
    //   [official 04: "show current count/size and empty-state information"]
    //   - invoices stored        : BST size()          or "No invoices"
    //   - pending invoices       : Queue size()        or "Queue is empty"
    //   - suppliers              : SupplierList size() or "No suppliers"
    //   - undo records           : Stack size() + latest snapshot ID via
    //                              Stack peek()         or "Nothing to undo"
    //   [team guide p.27 "sales and purchase invoices, outstanding balances"]
    //   - total SALES amount and total PURCHASE amount
    //   - receivables = sum of remaining of unpaid SALES (customers owe us)
    //   - payables    = sum of remaining of unpaid PURCHASE (we owe suppliers)
    void showReports() const;

    // REPORT 2 - All invoices sorted by ID: BST inorder
    //   [official R5 "inorder traversal"; 11 "BST search and traversal"]
    void showAllInvoices() const;

    // REPORT 3 - Tree traversals: BST preorder, then postorder
    //   [official R5 "preorder or postorder" - both are shown]
    void showInvoicesPreorder() const;
    void showInvoicesPostorder() const;

    // REPORT 4 - Course algorithm: Merge Sort (sorting.h)
    //   [official R6, 09 "show searching/sorting output", 11 demo]
    //   InvoiceBST::toArray -> mergeSortByRemaining -> print ALL invoices
    //   with their rank, largest remaining balance first (Paid ones last),
    //   ties in ID order. Works on a COPY: the BST is not changed.
    //   No invoices -> message.
    void showAlgorithmReport() const;

private:
    // DeleteMarks (owner: Mostafa, Part A only) - approved decision 5.
    // Records WHICH undo records were created by deleteInvoice, so Undo can
    // refuse to restore a deleted invoice over a NEWER invoice with the same ID.
    // One mark per live DELETE record: the undo-stack depth of that record
    // (undoStack.size() right after its push) and a full copy of it. Marks are
    // a LIFO subsequence of undoStack; edit and payment records have no mark.
    // Stays synchronized because no code removes or replaces an undo record
    // below the top (Part B's undoHistoryUsesSupplier restores the identical
    // Stack). deleteInvoice allocates the mark BEFORE changing the BST and
    // removes it again if the delete fails; undo inspects the top record with
    // peek and consumes the record and its mark only after the BST restore
    // succeeded. Manual linked stack, no STL; defined in src/invoice_manager.cpp.
    struct DeleteMarks {
    public:
        DeleteMarks();
        ~DeleteMarks();                                   // frees every node
        void push(int depth, const Invoice& snapshot);
        bool top(int& depth, Invoice& snapshot) const;    // false if empty
        bool pop();                                       // false if empty
        void discardDeeperThan(int stackSize);            // drops stale marks
        DeleteMarks(const DeleteMarks&) = delete;
        DeleteMarks& operator=(const DeleteMarks&) = delete;
    private:
        struct Node {
            int     depth;
            Invoice snapshot;
            Node*   next;
        };
        Node* head;                                       // newest mark
    };

    InvoiceBST     invoices;
    Queue          pending;
    Stack          undoStack;
    DeleteMarks    deleteMarks;     // Part A only; see above
    SupplierList   suppliers;
    string         lastMessage;
    PaymentReceipt lastReceipt;

    bool   validate(const Invoice& inv);              // R-ID, amounts, supplier...; sets lastMessage
    bool   isValidInvoiceID(const string& id) const;  // R-ID shape only
    double roundMoney(double value) const;            // R-MONEY
    bool   isPaid(const Invoice& inv) const;          // remaining counts as 0
    bool   isPending(const string& invoiceID);        // O(p) queue rotation
    void   removeFromPending(const string& invoiceID);// O(p) queue rotation
    // moveToFront (owner: Hala) - APPROVED behavior. O(p).
    //   ID present -> remove it from its position and put it at the FRONT;
    //                 all other entries keep their relative order.
    //   ID absent  -> do nothing (never inserts; not an enqueue or recovery
    //                 operation). Never creates duplicate IDs.
    void   moveToFront(const string& invoiceID);
    // syncPending (owner: Mostafa) - APPROVED behavior. O(p).
    //   unpaid, absent  -> enqueue at the rear
    //   unpaid, present -> leave it in its current position
    //   paid,   present -> remove it
    //   paid,   absent  -> do nothing
    //   Never changes the relative order of other entries; never moves a
    //   present invoice to the rear (payments do that themselves).
    void   syncPending(const Invoice& inv);
    bool   undoHistoryUsesSupplier(const string& supplierID); // O(u), Stack restored
};

#endif // INVOICE_MANAGER_H
