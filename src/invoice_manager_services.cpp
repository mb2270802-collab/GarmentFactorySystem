
#include "../include/invoice_manager.h"
#include "../include/sorting.h"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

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
    if (!std::isfinite(amount)) {
        lastMessage = "Invalid amount.";
        return false;
    }

    if (method != PAYMENT_CASH && method != PAYMENT_ELECTRONIC) {
        lastMessage = "Invalid payment method.";
        return false;
    }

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

    amount = roundMoney(amount);

    if (!std::isfinite(amount)) {
        lastMessage = "Invalid amount.";
        return false;
    }

    if (amount < MONEY_EPS) {
        lastMessage = "Payment amount must be greater than zero.";
        return false;
    }

    double balance = oldInv.remainingAmount;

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

    lastReceipt.invoiceID = frontID;
    lastReceipt.method = method;
    lastReceipt.amountReceived = amount;
    lastReceipt.amountApplied = applied;
    lastReceipt.changeReturned = change;
    lastReceipt.remainingBefore = balance;
    lastReceipt.remainingAfter = newInv.remainingAmount;
    lastReceipt.fullyPaid = paid;

    lastMessage = paid ? "Payment accepted. Invoice fully paid."
                       : "Payment accepted. Invoice partially paid.";

    return true;
}

const PaymentReceipt& InvoiceManager::getLastReceipt() const {
    return lastReceipt;
}

const string& InvoiceManager::getLastMessage() const {
    return lastMessage;
}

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

void InvoiceManager::showPendingInvoices() {
    if (pending.isEmpty()) {
        cout << "No pending invoices.\n";
        return;
    }

    string frontID;
    pending.front(frontID);

    cout << "Next to process: " << frontID << "\n";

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
    cout << "=== Report 1: Summary and system status ===\n";

    int n = invoices.size();

    if (n == 0) {
        cout << "Invoices stored  : No invoices\n";
    } else {
        cout << "Invoices stored  : " << n << "\n";
    }

    if (pending.isEmpty()) {
        cout << "Pending invoices : Queue is empty\n";
    } else {
        cout << "Pending invoices : " << pending.size() << "\n";
    }

    if (suppliers.isEmpty()) {
        cout << "Suppliers        : No suppliers\n";
    } else {
        cout << "Suppliers        : " << suppliers.size() << "\n";
    }

    Invoice latest;

    if (!undoStack.peek(latest)) {
        cout << "Undo records     : Nothing to undo\n";
    } else {
        cout << "Undo records     : " << undoStack.size()
             << " (latest snapshot: " << latest.invoiceID << ")\n";
    }

    double totalSales = 0;
    double totalPurchase = 0;
    double receivables = 0;
    double payables = 0;

    if (n > 0) {
        Invoice* arr = new Invoice[n];
        n = invoices.toArray(arr, n);

        for (int i = 0; i < n; i++) {
            if (arr[i].type == TYPE_SALES) {
                totalSales += arr[i].totalAmount;

                if (!isPaid(arr[i])) {
                    receivables += arr[i].remainingAmount;
                }
            } else if (arr[i].type == TYPE_PURCHASE) {
                totalPurchase += arr[i].totalAmount;

                if (!isPaid(arr[i])) {
                    payables += arr[i].remainingAmount;
                }
            }
        }

        delete[] arr;
    }

    const ios::fmtflags savedFlags = cout.flags();
    const streamsize savedPrecision = cout.precision();

    cout << fixed << setprecision(2);
    cout << "Total SALES      : " << totalSales << " EGP\n";
    cout << "Total PURCHASE   : " << totalPurchase << " EGP\n";
    cout << "Receivables      : " << receivables << " EGP\n";
    cout << "Payables         : " << payables << " EGP\n";

    cout.flags(savedFlags);
    cout.precision(savedPrecision);
}

void InvoiceManager::showAllInvoices() const {
    cout << "=== Report 2: All invoices sorted by ID ===\n";
    invoices.inorder();
}

void InvoiceManager::showInvoicesPreorder() const {
    cout << "=== Report 3a: Preorder (Root, Left, Right) ===\n";
    invoices.preorder();
}

void InvoiceManager::showInvoicesPostorder() const {
    cout << "=== Report 3b: Postorder (Left, Right, Root) ===\n";
    invoices.postorder();
}

static const int kRankWidth = 6;

static void printWithRank(const string& rankLabel, const string& capturedText) {
    const ios::fmtflags savedFlags = cout.flags();
    const streamsize savedPrecision = cout.precision();

    istringstream lines(capturedText);
    string line;
    bool first = true;

    while (getline(lines, line)) {
        string prefix = first ? rankLabel : string();
        cout << left << setw(kRankWidth) << prefix << line << "\n";
        first = false;
    }

    cout.flags(savedFlags);
    cout.precision(savedPrecision);
}

void InvoiceManager::showAlgorithmReport() const {
    cout << "=== Report 4: Invoices ranked by remaining balance (Merge Sort) ===\n";

    int n = invoices.size();

    if (n == 0) {
        cout << "No invoices to rank.\n";
        return;
    }

    Invoice* arr = new Invoice[n];
    n = invoices.toArray(arr, n);

    mergeSortByRemaining(arr, n);

    ostringstream captured;
    captured.copyfmt(cout);

    streambuf* original = cout.rdbuf(captured.rdbuf());
    printInvoiceTableHeader();
    cout.rdbuf(original);

    printWithRank("", captured.str());

    for (int i = 0; i < n; i++) {
        captured.str("");
        captured.clear();
        captured.copyfmt(cout);

        original = cout.rdbuf(captured.rdbuf());
        printInvoiceRow(arr[i]);
        cout.rdbuf(original);

        printWithRank("#" + to_string(i + 1), captured.str());
    }

    delete[] arr;
}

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
