// =====================================================================
//  invoice_manager.cpp  -  InvoiceManager PART A: invoices, validation, Undo
//  OWNER: Mostafa Mohamed (Team Leader)     Branch: feature/leader-invoices
//
//  Implements the contract documented in include/invoice_manager.h:
//  addInvoice, findInvoice, editInvoice, deleteInvoice, undoLastCorrection
//  and the shared helpers listed below. Rules followed: R-MONEY, R-ID,
//  R-QUEUE, R-UNDO, R-ATOMIC, D3, D5, F5 and section G of
//  docs/DESIGN_DECISIONS.md.
//
//  PART B (payments, suppliers, views, reports) is defined in
//  src/invoice_manager_services.cpp (owner: Hala Mohamed).
//  Every InvoiceManager method is defined in EXACTLY ONE of the two files.
//
//  SHARED HELPERS defined here (owner: Mostafa), callable from both parts:
//    validate, isValidInvoiceID, roundMoney, isPaid,
//    isPending, removeFromPending, syncPending
//  Part B must call them, never redefine them.
//
//  Atomicity (R-ATOMIC): every operation validates first. The only steps
//  that can fail after a change are BST remove/insert; each one has an
//  explicit rollback. The Queue is changed only AFTER every step that can
//  fail has succeeded (enqueue/dequeue rotations report no failure; only an
//  allocation failure can interrupt them, see F3 below), so a failed
//  operation never changes the Queue order. Part A never writes lastReceipt.
//
//  Allocation failure (std::bad_alloc; main.cpp does not catch it, so the
//  program ends): deleteInvoice and undoLastCorrection keep the Undo Stack
//  and DeleteMarks in step (F1/F2). Known limitations, out of Part A scope:
//   F3 - Queue rotations (isPending / removeFromPending / syncPending) can
//        drop an ID if an enqueue allocation fails mid-rotation.
//   F4 - BST has no in-place replace: an edit or edit/payment undo is
//        remove + insert, so an insert allocation failure loses the invoice.
// =====================================================================
#include "../include/invoice_manager.h"

#include <cmath>
#include <sstream>
#include <iomanip>

// ---------------- file-local helpers (not part of the class) ----------------

static bool isDigitChar(char c) {
    return c >= '0' && c <= '9';
}

// Value of the two digits starting at s[pos] (caller checked they are digits).
static int twoDigits(const string& s, int pos) {
    return (s[pos] - '0') * 10 + (s[pos + 1] - '0');
}

static bool isValidDate(const string& d) {
    if (d.size() != 10) return false;

    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) {
            if (d[i] != '-') return false;
        } else if (!isDigitChar(d[i])) {
            return false;
        }
    }

    int year = (d[0] - '0') * 1000 + (d[1] - '0') * 100
              + (d[2] - '0') * 10 + (d[3] - '0');
    int month = twoDigits(d, 5);
    int day = twoDigits(d, 8);

    if (year < 1 || month < 1 || month > 12 || day < 1) return false;

    static const int daysPerMonth[] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    int maxDay = daysPerMonth[month - 1];
    bool leapYear = (year % 400 == 0) ||
                    (year % 4 == 0 && year % 100 != 0);

    if (month == 2 && leapYear) maxDay = 29;
    return day <= maxDay;
}

// True for a real number (not NaN, not +/- infinity).
static bool isFiniteNumber(double v) {
    return std::isfinite(v);
}

// Formats a money value with exactly two decimals, e.g. 7000 -> "7000.00".
static string moneyText(double v) {
    std::ostringstream ss;
    ss << std::fixed << std::setprecision(2) << v;
    return ss.str();
}

// True if every field of a and b is identical (exact copy check).
static bool sameInvoice(const Invoice& a, const Invoice& b) {
    return a.invoiceID == b.invoiceID && a.type == b.type && a.partyID == b.partyID &&
           a.date == b.date && a.totalAmount == b.totalAmount &&
           a.paidAmount == b.paidAmount && a.remainingAmount == b.remainingAmount;
}

// ---------------- DeleteMarks (private metadata for decision 5) ----------------

InvoiceManager::DeleteMarks::DeleteMarks() : head(nullptr) {}

InvoiceManager::DeleteMarks::~DeleteMarks() {
    while (head != nullptr) {
        Node* next = head->next;
        delete head;
        head = next;
    }
}

// Single-expression construction: if copying the snapshot throws, the
// new-expression frees the node's memory itself (no leak) and the list is
// unchanged, because 'head' is assigned only after construction succeeded.
void InvoiceManager::DeleteMarks::push(int depth, const Invoice& snapshot) {
    head = new Node{depth, snapshot, head};
}

bool InvoiceManager::DeleteMarks::top(int& depth, Invoice& snapshot) const {
    if (head == nullptr) return false;
    depth = head->depth;
    snapshot = head->snapshot;
    return true;
}

bool InvoiceManager::DeleteMarks::pop() {
    if (head == nullptr) return false;
    Node* old = head;
    head = old->next;
    delete old;
    return true;
}

// A mark deeper than the current undo stack cannot belong to a live record.
// Marks are stored newest (deepest) first, so stale ones are at the head.
void InvoiceManager::DeleteMarks::discardDeeperThan(int stackSize) {
    while (head != nullptr && head->depth > stackSize) {
        pop();
    }
}

InvoiceManager::InvoiceManager() : lastMessage(""), lastReceipt(PaymentReceipt()) {}

// ---------------- invoices ----------------

// Adds a new invoice (see header). Not undoable: no snapshot is pushed.
bool InvoiceManager::addInvoice(const Invoice& inv) {
    // 1) Normalize money first (approved: round BEFORE validation).
    //    The typed remainingAmount is ignored and recomputed.
    Invoice v = inv;
    v.totalAmount     = roundMoney(v.totalAmount);
    v.paidAmount      = roundMoney(v.paidAmount);
    v.remainingAmount = roundMoney(v.totalAmount - v.paidAmount);

    // 2) Field rules (ID shape, type, party, date, amounts, supplier).
    if (!validate(v)) return false;          // validate set lastMessage

    // 3) Unique across PURCHASE and SALES (the BST key is the invoiceID).
    Invoice existing;
    if (invoices.search(v.invoiceID, existing)) {
        lastMessage = "Invoice ID " + v.invoiceID + " already exists.";
        return false;
    }

    // 4) Store it. The only step that changes anything before the Queue.
    if (!invoices.insert(v)) {
        lastMessage = "Could not store invoice " + v.invoiceID + ".";
        return false;
    }

    // 5) R-QUEUE: an unpaid invoice joins the REAR; a Paid one stays out.
    syncPending(v);

    lastMessage = "Invoice " + v.invoiceID + " added"
                + (isPaid(v) ? " (fully paid)." : " (pending, remaining "
                               + moneyText(v.remainingAmount) + " EGP).");
    return true;
}

// Returns a copy of the invoice; not found -> invoiceID "" (all amounts 0).
Invoice InvoiceManager::findInvoice(const string& invoiceID) const {
    Invoice result;
    if (!invoices.search(invoiceID, result)) {
        return Invoice();
    }
    return result;
}

// Administrative correction (approved D5). Never touches lastReceipt.
bool InvoiceManager::editInvoice(const Invoice& updated) {
    // 1) The invoice must exist (the ID itself cannot change).
    Invoice old;
    if (!invoices.search(updated.invoiceID, old)) {
        lastMessage = "Invoice " + updated.invoiceID + " not found.";
        return false;
    }

    // 2) Normalize the new values (remaining is always recomputed).
    Invoice v = updated;
    v.totalAmount     = roundMoney(v.totalAmount);
    v.paidAmount      = roundMoney(v.paidAmount);
    v.remainingAmount = roundMoney(v.totalAmount - v.paidAmount);

    // 3) Reject a no-op edit: nothing pushed, nothing changed.
    if (v.type == old.type && v.partyID == old.partyID && v.date == old.date &&
        std::fabs(v.totalAmount - old.totalAmount) < MONEY_EPS &&
        std::fabs(v.paidAmount  - old.paidAmount)  < MONEY_EPS) {
        lastMessage = "No changes: invoice " + v.invoiceID + " already has these values.";
        return false;
    }

    // 4) Same field rules as addInvoice (0 <= paid <= total, supplier...).
    if (!validate(v)) return false;

    // 5) Full OLD copy goes to the Stack BEFORE modifying (R-UNDO).
    undoStack.push(old);
    Invoice scratch;

    // 6) BST remove + insert, with rollback (R-ATOMIC).
    if (!invoices.remove(v.invoiceID)) {
        undoStack.pop(scratch);
        lastMessage = "Edit failed: could not update invoice " + v.invoiceID + ".";
        return false;
    }
    if (!invoices.insert(v)) {
        invoices.insert(old);
        undoStack.pop(scratch);
        lastMessage = "Edit failed: could not update invoice " + v.invoiceID + ".";
        return false;
    }

    // 7) R-QUEUE: Paid -> leaves the queue; unpaid and absent -> REAR;
    //    unpaid and already pending -> keeps its current position.
    syncPending(v);

    lastMessage = "Invoice " + v.invoiceID + " corrected (remaining "
                + moneyText(v.remainingAmount) + " EGP).";
    return true;
}

// Deletes a Paid invoice (approved B7). Undoable.
bool InvoiceManager::deleteInvoice(const string& invoiceID) {
    Invoice old;
    if (!invoices.search(invoiceID, old)) {
        lastMessage = "Invoice " + invoiceID + " not found.";
        return false;
    }
    if (!isPaid(old)) {
        lastMessage = "Cannot delete " + invoiceID + ": it has an outstanding balance of "
                    + moneyText(old.remainingAmount) + " EGP.";
        return false;
    }

    // Both allocations happen BEFORE the BST is modified (decision 5, F1):
    //   1) the DELETE mark for the record about to be pushed (its depth will
    //      be size + 1). If this allocation throws, nothing has changed.
    //   2) the undo record itself. If this push throws, the new mark is
    //      removed again (pop never allocates) and the exception propagates
    //      with every structure exactly as before.
    // So a deleted invoice can never end up without its matching mark.
    deleteMarks.discardDeeperThan(undoStack.size());
    deleteMarks.push(undoStack.size() + 1, old);
    try {
        undoStack.push(old);
    } catch (...) {
        deleteMarks.pop();
        throw;
    }

    // 3) Modify the BST; on failure roll back both the record and the mark.
    if (!invoices.remove(invoiceID)) {
        Invoice scratch;
        undoStack.pop(scratch);
        deleteMarks.pop();
        lastMessage = "Delete failed: could not remove invoice " + invoiceID + ".";
        return false;
    }

    // A Paid invoice is never pending; this is only a safety net and keeps
    // the relative order of every other entry.
    removeFromPending(invoiceID);

    lastMessage = "Invoice " + invoiceID + " deleted.";
    return true;
}

// ---------------- undo ----------------

// Restores the newest snapshot (approved F5 / D3). Never changes lastReceipt.
// F2: the top record is only INSPECTED (peek) while validating. Every
// rejection returns before the Stack, DeleteMarks or BST is touched, so the
// exact record and its mark stay in place with no allocation needed to put
// anything back. The record and its mark are consumed only after the BST
// restore has succeeded.
bool InvoiceManager::undoLastCorrection() {
    deleteMarks.discardDeeperThan(undoStack.size());
    int depth = undoStack.size();       // depth of the top record

    Invoice snap;
    if (!undoStack.peek(snap)) {
        lastMessage = "Nothing to undo.";
        return false;
    }

    // Classify the record: DELETE only if the newest mark sits at exactly
    // this depth AND holds an identical copy. Edit / payment records
    // (Part A edits, Part B payments) never have a mark.
    bool isDelete = false;
    int markDepth = 0;
    Invoice markSnap;
    if (deleteMarks.top(markDepth, markSnap) && markDepth == depth) {
        if (!sameInvoice(markSnap, snap)) {
            // Cannot happen with the current code; refuse rather than guess.
            lastMessage = "Cannot undo: the undo history is inconsistent. Nothing was changed.";
            return false;
        }
        isDelete = true;
    }

    // Integrity check BEFORE changing anything: a PURCHASE snapshot needs a
    // registered supplier. (removeSupplier prevents this; safety net only.)
    if (snap.type == TYPE_PURCHASE) {
        Supplier s;
        if (!suppliers.search(snap.partyID, s)) {
            lastMessage = "Cannot undo " + snap.invoiceID + ": supplier "
                        + snap.partyID + " no longer exists.";
            return false;
        }
    }

    // 1) Restore the invoice in the BST.
    //    DELETE record: the ID must be free. If a NEWER invoice now uses it,
    //    refuse (approved decision 5): nothing is deleted or overwritten.
    //    Edit / payment record: present -> replace it; absent -> insert it.
    Invoice current;
    bool existed = invoices.search(snap.invoiceID, current);
    if (isDelete && existed) {
        lastMessage = "Cannot undo the deletion of " + snap.invoiceID
                    + ": a newer invoice now uses this ID. Nothing was changed.";
        return false;
    }
    if (existed && !invoices.remove(snap.invoiceID)) {
        lastMessage = "Undo failed: could not update invoice " + snap.invoiceID + ".";
        return false;
    }
    if (!invoices.insert(snap)) {
        if (existed) invoices.insert(current);
        lastMessage = "Undo failed: could not restore invoice " + snap.invoiceID + ".";
        return false;
    }

    // The BST restore succeeded: consume the record, then its mark.
    // Popping into 'snap' (which already holds an identical copy with enough
    // string capacity) does not need to allocate; DeleteMarks::pop never
    // allocates. So nothing after the BST restore can fail before these
    // two structures are back in step.
    undoStack.pop(snap);
    if (isDelete) deleteMarks.pop();

    // 2) + 3) F5: remove the ID if present, then unpaid -> REAR,
    //         paid -> stays out. Other entries keep their order.
    //    (Known limitation F3: an allocation failure inside these Queue
    //    rotations can drop an ID; see the file header.)
    removeFromPending(snap.invoiceID);
    syncPending(snap);

    lastMessage = "Undo: invoice " + snap.invoiceID + " restored (remaining "
                + moneyText(snap.remainingAmount) + " EGP).";
    return true;
}

// ---------------- shared helpers (owner: Mostafa, used by A and B) ----------------

// Field rules shared by add and edit. Does NOT check ID uniqueness (edit
// reuses an existing ID). Expects money already rounded. Sets lastMessage
// only on failure.
bool InvoiceManager::validate(const Invoice& inv) {
    if (!isValidInvoiceID(inv.invoiceID)) {
        lastMessage = "Invalid invoice ID '" + inv.invoiceID
                    + "': use INV- followed by 3 digits (INV-001 to INV-999).";
        return false;
    }
    if (inv.type != TYPE_PURCHASE && inv.type != TYPE_SALES) {
        lastMessage = "Invalid type '" + inv.type + "': use PURCHASE or SALES.";
        return false;
    }
    if (inv.partyID.empty()) {
        lastMessage = "Party ID (supplier or customer) must not be empty.";
        return false;
    }
    if (!isValidDate(inv.date)) {
        lastMessage = "Invalid date '" + inv.date
                    + "': use a valid Gregorian date in YYYY-MM-DD format.";
        return false;
    }
    if (!isFiniteNumber(inv.totalAmount) || !isFiniteNumber(inv.paidAmount)) {
        lastMessage = "Amounts must be valid numbers.";
        return false;
    }
    if (inv.totalAmount < 0) {
        lastMessage = "Total amount cannot be negative.";
        return false;
    }
    if (inv.paidAmount < 0) {
        lastMessage = "Paid amount cannot be negative.";
        return false;
    }
    if (inv.paidAmount > inv.totalAmount) {
        lastMessage = "Paid amount (" + moneyText(inv.paidAmount)
                    + ") cannot exceed the total (" + moneyText(inv.totalAmount) + ").";
        return false;
    }
    if (inv.type == TYPE_PURCHASE) {
        Supplier s;
        if (!suppliers.search(inv.partyID, s)) {
            lastMessage = "Supplier " + inv.partyID + " is not registered.";
            return false;
        }
    }
    return true;
}

// R-ID shape: "INV-" + exactly 3 digits, INV-001 .. INV-999 (INV-000 rejected).
bool InvoiceManager::isValidInvoiceID(const string& id) const {
    const string::size_type prefixLen = INVOICE_ID_PREFIX.size();
    if (id.size() != prefixLen + INVOICE_ID_DIGITS) return false;
    if (id.compare(0, prefixLen, INVOICE_ID_PREFIX) != 0) return false;

    bool allZero = true;
    for (string::size_type i = prefixLen; i < id.size(); i++) {
        if (!isDigitChar(id[i])) return false;
        if (id[i] != '0') allZero = false;
    }
    return !allZero;
}

// R-MONEY: round half away from zero to 2 decimals; |x| < MONEY_EPS -> 0.
// The tiny 1e-9 nudge absorbs binary errors such as 100.005 * 100 =
// 10000.4999999... so 100.005 -> 100.01. NaN / infinity pass through
// unchanged and are rejected by validate().
double InvoiceManager::roundMoney(double value) const {
    if (!isFiniteNumber(value)) return value;
    double r = (value < 0) ? -std::floor(-value * 100.0 + 0.5 + 1e-9) / 100.0
                           :  std::floor( value * 100.0 + 0.5 + 1e-9) / 100.0;
    if (std::fabs(r) < MONEY_EPS) return 0.0;   // also turns -0.0 into 0.0
    return r;
}

// Paid = remaining counts as 0 (R-MONEY).
bool InvoiceManager::isPaid(const Invoice& inv) const {
    return std::fabs(inv.remainingAmount) < MONEY_EPS;
}

// True if invoiceID is in the Queue. Rotates size() times: order unchanged.
bool InvoiceManager::isPending(const string& invoiceID) {
    bool found = false;
    int n = pending.size();
    for (int i = 0; i < n; i++) {
        string id;
        pending.dequeue(id);
        if (id == invoiceID) found = true;
        pending.enqueue(id);
    }
    return found;
}

// Removes invoiceID from the Queue if present (every copy, defensively);
// all other entries keep their relative order. Absent -> no change.
void InvoiceManager::removeFromPending(const string& invoiceID) {
    int n = pending.size();
    for (int i = 0; i < n; i++) {
        string id;
        pending.dequeue(id);
        if (id != invoiceID) pending.enqueue(id);
    }
}

// syncPending - APPROVED behavior (see include/invoice_manager.h):
//   unpaid+absent -> enqueue at rear | unpaid+present -> leave in place |
//   paid+present -> remove | paid+absent -> nothing. Order of others kept.
void InvoiceManager::syncPending(const Invoice& inv) {
    bool present = isPending(inv.invoiceID);
    bool paid    = isPaid(inv);

    if (!paid && !present) {
        pending.enqueue(inv.invoiceID);
    } else if (paid && present) {
        removeFromPending(inv.invoiceID);
    }
    // unpaid+present and paid+absent: nothing to do.
}
