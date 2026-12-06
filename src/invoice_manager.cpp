#include "../include/invoice_manager.h"

#include <cmath>

using namespace std;

static bool isDigitChar(char c) {
    return c >= '0' && c <= '9';
}

static int twoDigits(const string& s, int pos) {
    return (s[pos] - '0') * 10 + (s[pos + 1] - '0');
}

static bool isValidDate(const string& d) {
    if (d.size() != 10) {
        return false;
    }

    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) {
            if (d[i] != '-') {
                return false;
            }
        } else if (!isDigitChar(d[i])) {
            return false;
        }
    }

    int year = twoDigits(d, 0) * 100 + twoDigits(d, 2);
    int month = twoDigits(d, 5);
    int day = twoDigits(d, 8);

    if (year < 1 || month < 1 || month > 12 || day < 1) {
        return false;
    }

    static const int daysPerMonth[] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    int maxDay = daysPerMonth[month - 1];
    bool leapYear = (year % 400 == 0) ||
                    (year % 4 == 0 && year % 100 != 0);

    if (month == 2 && leapYear) {
        maxDay = 29;
    }

    return day <= maxDay;
}

static bool sameInvoice(const Invoice& a, const Invoice& b) {
    return a.invoiceID == b.invoiceID &&
           a.type == b.type &&
           a.partyID == b.partyID &&
           a.date == b.date &&
           a.totalAmount == b.totalAmount &&
           a.paidAmount == b.paidAmount &&
           a.remainingAmount == b.remainingAmount;
}

InvoiceManager::DeleteMarks::DeleteMarks() : head(nullptr) {}

InvoiceManager::DeleteMarks::~DeleteMarks() {
    while (head != nullptr) {
        Node* next = head->next;
        delete head;
        head = next;
    }
}

void InvoiceManager::DeleteMarks::push(int depth, const Invoice& snapshot) {
    head = new Node{depth, snapshot, head};
}

bool InvoiceManager::DeleteMarks::top(int& depth, Invoice& snapshot) const {
    if (head == nullptr) {
        return false;
    }

    depth = head->depth;
    snapshot = head->snapshot;
    return true;
}

bool InvoiceManager::DeleteMarks::pop() {
    if (head == nullptr) {
        return false;
    }

    Node* old = head;
    head = old->next;
    delete old;
    return true;
}

void InvoiceManager::DeleteMarks::discardDeeperThan(int stackSize) {
    while (head != nullptr && head->depth > stackSize) {
        pop();
    }
}

bool InvoiceManager::DeleteMarks::contains(const string& invoiceID) const {
    Node* current = head;

    while (current != nullptr) {
        if (current->snapshot.invoiceID == invoiceID) {
            return true;
        }

        current = current->next;
    }

    return false;
}

InvoiceManager::InvoiceManager() : lastMessage(""), lastReceipt(PaymentReceipt()) {}

bool InvoiceManager::addInvoice(const Invoice& inv) {
    Invoice v = inv;
    v.totalAmount = roundMoney(v.totalAmount);
    v.paidAmount = roundMoney(v.paidAmount);
    v.remainingAmount = roundMoney(v.totalAmount - v.paidAmount);

    if (!validate(v)) {
        return false;
    }

    if (deleteMarks.contains(v.invoiceID)) {
        lastMessage = "Invoice ID " + v.invoiceID + " is still reserved by the undo history.";
        return false;
    }

    if (!invoices.insert(v)) {
        lastMessage = "Invoice ID " + v.invoiceID + " already exists.";
        return false;
    }

    syncPending(v);

    lastMessage = "Invoice " + v.invoiceID + " added"
                + (isPaid(v) ? " (fully paid)." : " (pending, remaining "
                               + moneyText(v.remainingAmount) + " EGP).");

    return true;
}

Invoice InvoiceManager::findInvoice(const string& invoiceID) const {
    Invoice result;

    if (!invoices.search(invoiceID, result)) {
        return Invoice();
    }

    return result;
}

bool InvoiceManager::editInvoice(const Invoice& updated) {
    Invoice old;

    if (!invoices.search(updated.invoiceID, old)) {
        lastMessage = "Invoice " + updated.invoiceID + " not found.";
        return false;
    }

    Invoice v = updated;
    v.totalAmount = roundMoney(v.totalAmount);
    v.paidAmount = roundMoney(v.paidAmount);
    v.remainingAmount = roundMoney(v.totalAmount - v.paidAmount);

    if (v.type == old.type && v.partyID == old.partyID && v.date == old.date &&
        fabs(v.totalAmount - old.totalAmount) < MONEY_EPS &&
        fabs(v.paidAmount - old.paidAmount) < MONEY_EPS) {
        lastMessage = "No changes: invoice " + v.invoiceID + " already has these values.";
        return false;
    }

    if (!validate(v)) {
        return false;
    }

    undoStack.push(old);
    Invoice scratch;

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

    syncPending(v);

    lastMessage = "Invoice " + v.invoiceID + " corrected (remaining "
                + moneyText(v.remainingAmount) + " EGP).";

    return true;
}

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

    deleteMarks.discardDeeperThan(undoStack.size());
    deleteMarks.push(undoStack.size() + 1, old);

    try {
        undoStack.push(old);
    } catch (...) {
        deleteMarks.pop();
        throw;
    }

    if (!invoices.remove(invoiceID)) {
        Invoice scratch;
        undoStack.pop(scratch);
        deleteMarks.pop();
        lastMessage = "Delete failed: could not remove invoice " + invoiceID + ".";
        return false;
    }

    removeFromPending(invoiceID);

    lastMessage = "Invoice " + invoiceID + " deleted.";
    return true;
}

bool InvoiceManager::undoLastCorrection() {
    deleteMarks.discardDeeperThan(undoStack.size());
    int depth = undoStack.size();

    Invoice snap;

    if (!undoStack.peek(snap)) {
        lastMessage = "Nothing to undo.";
        return false;
    }

    bool isDelete = false;
    int markDepth = 0;
    Invoice markSnap;

    if (deleteMarks.top(markDepth, markSnap) && markDepth == depth) {
        if (!sameInvoice(markSnap, snap)) {
            lastMessage = "Cannot undo: the undo history is inconsistent. Nothing was changed.";
            return false;
        }

        isDelete = true;
    }

    if (snap.type == TYPE_PURCHASE) {
        Supplier s;

        if (!suppliers.search(snap.partyID, s)) {
            lastMessage = "Cannot undo " + snap.invoiceID + ": supplier "
                        + snap.partyID + " no longer exists.";
            return false;
        }
    }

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
        if (existed) {
            invoices.insert(current);
        }

        lastMessage = "Undo failed: could not restore invoice " + snap.invoiceID + ".";
        return false;
    }

    undoStack.pop(snap);

    if (isDelete) {
        deleteMarks.pop();
    }

    removeFromPending(snap.invoiceID);

    if (!isPaid(snap)) {
        pending.enqueue(snap.invoiceID);
    }

    lastMessage = "Undo: invoice " + snap.invoiceID + " restored (remaining "
                + moneyText(snap.remainingAmount) + " EGP).";

    return true;
}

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

    if (!std::isfinite(inv.totalAmount) || !std::isfinite(inv.paidAmount)) {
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

bool InvoiceManager::isValidInvoiceID(const string& id) const {
    const string::size_type prefixLen = INVOICE_ID_PREFIX.size();

    if (id.size() != prefixLen + INVOICE_ID_DIGITS) {
        return false;
    }

    if (id.compare(0, prefixLen, INVOICE_ID_PREFIX) != 0) {
        return false;
    }

    bool allZero = true;

    for (string::size_type i = prefixLen; i < id.size(); i++) {
        if (!isDigitChar(id[i])) {
            return false;
        }

        if (id[i] != '0') {
            allZero = false;
        }
    }

    return !allZero;
}

double InvoiceManager::roundMoney(double value) const {
    if (!std::isfinite(value)) {
        return value;
    }

    double r = 0.0;

    if (value < 0) {
        r = -floor(-value * 100.0 + 0.5 + 1e-9) / 100.0;
    } else {
        r = floor(value * 100.0 + 0.5 + 1e-9) / 100.0;
    }

    if (fabs(r) < MONEY_EPS) {
        return 0.0;
    }

    return r;
}

bool InvoiceManager::isPaid(const Invoice& inv) const {
    return fabs(inv.remainingAmount) < MONEY_EPS;
}

bool InvoiceManager::isPending(const string& invoiceID) {
    bool found = false;
    int n = pending.size();

    for (int i = 0; i < n; i++) {
        string id;
        pending.dequeue(id);

        if (id == invoiceID) {
            found = true;
        }

        pending.enqueue(id);
    }

    return found;
}

void InvoiceManager::removeFromPending(const string& invoiceID) {
    int n = pending.size();

    for (int i = 0; i < n; i++) {
        string id;
        pending.dequeue(id);

        if (id != invoiceID) {
            pending.enqueue(id);
        }
    }
}

void InvoiceManager::syncPending(const Invoice& inv) {
    bool present = isPending(inv.invoiceID);
    bool paid = isPaid(inv);

    if (!paid && !present) {
        pending.enqueue(inv.invoiceID);
    } else if (paid && present) {
        removeFromPending(inv.invoiceID);
    }
}
