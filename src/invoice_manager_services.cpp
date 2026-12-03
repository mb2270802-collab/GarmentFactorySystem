// =====================================================================
//  invoice_manager_services.cpp  -  InvoiceManager PART B:
//  payments, receipts, suppliers, pending view and the four reports
//  OWNER: Hala Mohamed                      Branch: feature/manager-services
//
//  Implemented by Hala: payment processing, receipts, suppliers, the pending
//  view and the four reports. The behavior follows the contract documented in
//  include/invoice_manager.h.
//
//  PART A (constructor, add/find/edit/delete, Undo, shared helpers) is in
//  src/invoice_manager.cpp (owner: Mostafa Mohamed). Do NOT redefine any
//  Part A function here; call the shared helpers instead:
//    validate, isValidInvoiceID, roundMoney, isPaid,
//    isPending, removeFromPending, syncPending
//
//  HELPERS defined here (owner: Hala), also callable from Part A:
//    moveToFront, undoHistoryUsesSupplier
// =====================================================================
#include "../include/invoice_manager.h"
#include "../include/sorting.h"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

// ---------------- payments ----------------
Invoice InvoiceManager::nextPendingInvoice() const {
    string frontID;
    if (!pending.front(frontID)) {
        return Invoice();
    }

    Invoice result;
    if (!invoices.search(frontID, result)) {
        return Invoice();
    }

    return result;
}

bool InvoiceManager::processPendingInvoice(double amount, PaymentMethod method) {
    string frontID;
    if (!pending.front(frontID)) {
        lastMessage = "No pending invoices to process.";
        return false;
    }

    Invoice oldInv;
    if (!invoices.search(frontID, oldInv)) {
        lastMessage = "The first pending invoice was not found in storage.";
        return false;
    }

    if (!std::isfinite(amount)) {
        lastMessage = "Invalid amount.";
        return false;
    }

    amount = roundMoney(amount);
    double balance = oldInv.remainingAmount;

    if (amount < MONEY_EPS) {
        lastMessage = "Payment amount must be greater than zero.";
        return false;
    }
    if (method == PAYMENT_ELECTRONIC && amount - balance >= MONEY_EPS) {
        lastMessage = "Electronic payment cannot exceed the remaining balance.";
        return false;
    }

    double applied = amount;
    double change = 0;
    if (amount > balance) {
        applied = balance;
        change = roundMoney(amount - balance);
    }

    Invoice newInv = oldInv;
    newInv.paidAmount = roundMoney(oldInv.paidAmount + applied);
    newInv.remainingAmount = roundMoney(oldInv.totalAmount - newInv.paidAmount);

    undoStack.push(oldInv);

    Invoice scratch;
    if (!invoices.remove(frontID)) {
        undoStack.pop(scratch);
        lastMessage = "Payment failed: could not update the invoice.";
        return false;
    }
    if (!invoices.insert(newInv)) {
        invoices.insert(oldInv);
        undoStack.pop(scratch);
        lastMessage = "Payment failed: could not update the invoice.";
        return false;
    }

    string removed;
    pending.dequeue(removed);
    bool paid = isPaid(newInv);
    if (!paid) {
        pending.enqueue(frontID);
    }

    lastReceipt.invoiceID       = frontID;
    lastReceipt.method          = method;
    lastReceipt.amountReceived  = amount;
    lastReceipt.amountApplied   = applied;
    lastReceipt.changeReturned  = change;
    lastReceipt.remainingBefore = balance;
    lastReceipt.remainingAfter  = newInv.remainingAmount;
    lastReceipt.fullyPaid       = paid;

    lastMessage = paid ? "Payment accepted. Invoice fully paid."
                       : "Payment accepted. Invoice partially paid.";
    return true;
}

const PaymentReceipt& InvoiceManager::getLastReceipt() const { return lastReceipt; }

// Shared by both parts: both parts WRITE lastMessage; this getter only reads it.
const string& InvoiceManager::getLastMessage() const { return lastMessage; }

// ---------------- suppliers ----------------

bool InvoiceManager::addSupplier(const Supplier& s) {

    if (s.supplierID.empty() || s.name.empty() || s.phone.empty()) {
        lastMessage = "Supplier ID, name and phone must not be empty.";
        return false;
    }

    if (!suppliers.insert(s)) {
        lastMessage = "A supplier with this ID already exists.";
        return false;
    }

    lastMessage = "Supplier added.";
    return true;
}

bool InvoiceManager::removeSupplier(const string& supplierID) {

    Supplier existing;
    if (!suppliers.search(supplierID, existing)) {
        lastMessage = "Supplier not found.";
        return false;
    }

    int n = invoices.size();
    if (n > 0) {
        Invoice* arr = new Invoice[n];
        n = invoices.toArray(arr, n);

        bool used = false;
        for (int i = 0; i < n; i++) {
            if (arr[i].type == TYPE_PURCHASE && arr[i].partyID == supplierID) {
                used = true;
                break;
            }
        }
        delete[] arr;

        if (used) {
            lastMessage = "Cannot remove: a purchase invoice uses this supplier.";
            return false;
        }
    }

    if (undoHistoryUsesSupplier(supplierID)) {
        lastMessage = "Cannot remove: the undo history uses this supplier.";
        return false;
    }

    if (!suppliers.remove(supplierID)) {
        lastMessage = "Supplier not found.";
        return false;
    }

    lastMessage = "Supplier removed.";
    return true;
}

Supplier InvoiceManager::findSupplier(const string& supplierID) const {
    Supplier result;
    if (!suppliers.search(supplierID, result)) {
        return Supplier();
    }
    return result;
}

void InvoiceManager::displaySuppliers() const {
    suppliers.display();
}

// ---------------- pending view and reports ----------------

void InvoiceManager::showPendingInvoices() {
    if (pending.isEmpty()) {
        std::cout << "No pending invoices.\n";
        return;
    }

    string frontID;
    pending.front(frontID);
    std::cout << "Next to process: " << frontID << "\n";

    printInvoiceTableHeader();

    int n = pending.size();
    for (int i = 0; i < n; i++) {
        string id;
        pending.dequeue(id);

        Invoice inv;
        if (invoices.search(id, inv)) {
            printInvoiceRow(inv);
        }

        pending.enqueue(id);
    }
}

void InvoiceManager::showReports() const {
    std::cout << "=== Report 1: Summary and system status ===\n";

    int n = invoices.size();
    if (n == 0) std::cout << "Invoices stored  : No invoices\n";
    else        std::cout << "Invoices stored  : " << n << "\n";

    if (pending.isEmpty()) std::cout << "Pending invoices : Queue is empty\n";
    else                   std::cout << "Pending invoices : " << pending.size() << "\n";

    if (suppliers.isEmpty()) std::cout << "Suppliers        : No suppliers\n";
    else                     std::cout << "Suppliers        : " << suppliers.size() << "\n";

    Invoice latest;
    if (!undoStack.peek(latest)) {
        std::cout << "Undo records     : Nothing to undo\n";
    } else {
        std::cout << "Undo records     : " << undoStack.size()
                  << " (latest snapshot: " << latest.invoiceID << ")\n";
    }

    double totalSales = 0, totalPurchase = 0, receivables = 0, payables = 0;

    if (n > 0) {
        Invoice* arr = new Invoice[n];
        n = invoices.toArray(arr, n);

        for (int i = 0; i < n; i++) {
            if (arr[i].type == TYPE_SALES) {
                totalSales += arr[i].totalAmount;
                if (!isPaid(arr[i])) receivables += arr[i].remainingAmount;
            } else if (arr[i].type == TYPE_PURCHASE) {
                totalPurchase += arr[i].totalAmount;
                if (!isPaid(arr[i])) payables += arr[i].remainingAmount;
            }
        }
        delete[] arr;
    }

    // Save the caller's stream formatting so fixed/setprecision(2)
    // do not leak into later output; restored right after the totals.
    const std::ios::fmtflags savedFlags = std::cout.flags();
    const std::streamsize savedPrecision = std::cout.precision();

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Total SALES      : " << totalSales    << " EGP\n";
    std::cout << "Total PURCHASE   : " << totalPurchase << " EGP\n";
    std::cout << "Receivables      : " << receivables   << " EGP\n";
    std::cout << "Payables         : " << payables      << " EGP\n";

    std::cout.flags(savedFlags);
    std::cout.precision(savedPrecision);
}

void InvoiceManager::showAllInvoices() const {
    std::cout << "=== Report 2: All invoices sorted by ID ===\n";
    invoices.inorder();
}

void InvoiceManager::showInvoicesPreorder() const {
    std::cout << "=== Report 3a: Preorder (Root, Left, Right) ===\n";
    invoices.preorder();
}

void InvoiceManager::showInvoicesPostorder() const {
    std::cout << "=== Report 3b: Postorder (Left, Right, Root) ===\n";
    invoices.postorder();
}

// Report 4 helper: runs a print function, captures what it writes to cout,
// and re-emits every line behind a fixed-width rank column (kRankWidth).
// 'rankLabel' goes on the first line only; later lines get blank padding.
// The table's own columns therefore never shift, whatever the rank width.
static const int kRankWidth = 6;

template <typename PrintFn>
static void printWithRankColumn(const std::string& rankLabel, PrintFn printFn) {
    std::ostringstream captured;
    captured.copyfmt(std::cout);                  // keep the same number formatting
    std::streambuf* original = std::cout.rdbuf(captured.rdbuf());
    printFn();
    std::cout.rdbuf(original);

    const std::ios::fmtflags savedFlags = std::cout.flags();

    std::istringstream lines(captured.str());
    std::string line;
    bool first = true;
    while (std::getline(lines, line)) {
        std::string prefix = first ? rankLabel : std::string();
        std::cout << std::left << std::setw(kRankWidth) << prefix << line << "\n";
        first = false;
    }

    std::cout.flags(savedFlags);   // do not leave left/right alignment changed
}

void InvoiceManager::showAlgorithmReport() const {
    std::cout << "=== Report 4: Invoices ranked by remaining balance (Merge Sort) ===\n";

    int n = invoices.size();
    if (n == 0) {
        std::cout << "No invoices to rank.\n";
        return;
    }

    Invoice* arr = new Invoice[n];
    n = invoices.toArray(arr, n);

    mergeSortByRemaining(arr, n);

    printWithRankColumn("", [this]() { printInvoiceTableHeader(); });
    for (int i = 0; i < n; i++) {
        std::string label = "#" + std::to_string(i + 1);
        printWithRankColumn(label, [this, &arr, i]() { printInvoiceRow(arr[i]); });
    }

    delete[] arr;
}

// ---------------- helpers (owner: Hala, callable by both parts) ----------------

// moveToFront - APPROVED behavior (see include/invoice_manager.h):
//   present -> move to the FRONT, others keep their relative order |
//   absent -> do nothing (never inserts, never duplicates).
void InvoiceManager::moveToFront(const string& invoiceID) {
    int n = pending.size();
    bool found = false;

    for (int i = 0; i < n; i++) {
        string id;
        pending.dequeue(id);
        if (id == invoiceID) {
            found = true;
        } else {
            pending.enqueue(id);
        }
    }

    if (!found) {
        return;
    }

    pending.enqueue(invoiceID);

    for (int i = 0; i < n - 1; i++) {
        string id;
        pending.dequeue(id);
        pending.enqueue(id);
    }
}

bool InvoiceManager::undoHistoryUsesSupplier(const string& supplierID) {
    Stack temp;
    bool found = false;
    Invoice snap;

    while (undoStack.pop(snap)) {
        if (snap.type == TYPE_PURCHASE && snap.partyID == supplierID) {
            found = true;
        }
        temp.push(snap);
    }

    while (temp.pop(snap)) {
        undoStack.push(snap);
    }

    return found;
}