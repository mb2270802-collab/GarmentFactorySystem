// =====================================================================
//  main.cpp  -  Console menu (user interface only)
//  OWNER: Team Leader
//
//  main.cpp NEVER touches Stack/Queue/BST/List directly.
//  It only reads input, calls InvoiceManager, and prints the result.
// =====================================================================
#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <cstdlib>
#include "../include/invoice_manager.h"

using namespace std;

// --------------------------- input helpers ---------------------------

// Removes spaces/tabs at both ends of s.
static string trim(const string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

// Converts s to UPPERCASE (manual loop, no extra library).
static string toUpper(string s) {
    for (size_t i = 0; i < s.size(); i++)
        if (s[i] >= 'a' && s[i] <= 'z') s[i] = s[i] - 'a' + 'A';
    return s;
}

// Formats a money value with 2 decimals, e.g. 5000 -> "5000.00".
static string money(double value) {
    stringstream ss;
    ss << fixed << setprecision(2) << value;
    return ss.str();
}

// Reads a whole line. Exits cleanly if input ends (Ctrl+Z / Ctrl+D).
static string readLine(const string& prompt) {
    cout << prompt;
    string line;
    if (!getline(cin, line)) {
        cout << "\nInput closed. Goodbye.\n";
        exit(0);
    }
    return trim(line);
}

// Keeps asking until the user types something.
static string readNonEmpty(const string& prompt) {
    while (true) {
        string s = readLine(prompt);
        if (!s.empty()) return s;
        cout << "  Value cannot be empty.\n";
    }
}

// Tries to turn text into a number. Returns false for "12abc", "", etc.
static bool parseDouble(const string& text, double& value) {
    stringstream ss(text);
    double v;
    char extra;
    if (!(ss >> v)) return false;
    if (ss >> extra) return false;   // garbage after the number
    value = v;
    return true;
}

// Keeps asking until a valid number is typed.
// (Negative numbers are allowed here on purpose: InvoiceManager must reject them.)
static double readAmount(const string& prompt) {
    while (true) {
        double v;
        if (parseDouble(readLine(prompt), v)) return v;
        cout << "  Please enter a number, e.g. 1500 or 1500.50\n";
    }
}

// Reads a whole-number menu choice between minV and maxV.
static int readChoice(const string& prompt, int minV, int maxV) {
    while (true) {
        double v;
        // range is checked BEFORE converting to int (avoids overflow on huge input)
        if (parseDouble(readLine(prompt), v) && v >= minV && v <= maxV && v == (int)v)
            return (int)v;
        cout << "  Choose a number from " << minV << " to " << maxV << ".\n";
    }
}

// Reads invoice type. Accepts P / PURCHASE / S / SALES (any case).
static string readType(const string& prompt) {
    while (true) {
        string t = toUpper(readLine(prompt));
        if (t == "P" || t == TYPE_PURCHASE) return TYPE_PURCHASE;
        if (t == "S" || t == TYPE_SALES)    return TYPE_SALES;
        cout << "  Type must be PURCHASE (P) or SALES (S).\n";
    }
}

static void printResult(bool ok, const string& message) {
    cout << (ok ? "  [OK] " : "  [FAILED] ") << message << "\n";
}

// Asks a yes/no question. Accepts y / yes / n / no (any case).
static bool readYesNo(const string& prompt) {
    while (true) {
        string a = toUpper(readLine(prompt));
        if (a == "Y" || a == "YES") return true;
        if (a == "N" || a == "NO")  return false;
        cout << "  Please answer y or n.\n";
    }
}

// (named waitForEnter, not pause, because pause() already exists in POSIX)
static void waitForEnter() {
    readLine("\nPress Enter to continue...");
}

// ---------------------------- menu actions ---------------------------

static void addInvoiceUI(InvoiceManager& mgr) {
    cout << "\n--- Add New Invoice ---\n";
    Invoice inv;
    inv.invoiceID       = toUpper(readNonEmpty("Invoice ID (format INV-001 ... INV-999): "));
    inv.type            = readType("Type (P = PURCHASE, S = SALES): ");
    inv.partyID         = toUpper(readNonEmpty(inv.type == TYPE_PURCHASE
                                   ? "Supplier ID: " : "Customer ID: "));
    inv.date            = readNonEmpty("Date (YYYY-MM-DD): ");
    inv.totalAmount     = readAmount("Total amount (EGP): ");
    inv.paidAmount      = readAmount("Paid amount  (EGP): ");
    inv.remainingAmount = 0.0;          // InvoiceManager computes it

    bool ok = mgr.addInvoice(inv);
    printResult(ok, mgr.getLastMessage());
}

static void searchInvoiceUI(InvoiceManager& mgr) {
    cout << "\n--- Search Invoice ---\n";
    string id = toUpper(readNonEmpty("Invoice ID: "));
    Invoice found = mgr.findInvoice(id);
    if (found.invoiceID.empty()) {
        cout << "  Invoice " << id << " not found.\n";
    } else {
        cout << "\n";
        printInvoice(found);
    }
}

// Shows current values; pressing Enter keeps the old value.
static void editInvoiceUI(InvoiceManager& mgr) {
    cout << "\n--- Edit Invoice ---\n";
    string id = toUpper(readNonEmpty("Invoice ID to edit: "));
    Invoice inv = mgr.findInvoice(id);
    if (inv.invoiceID.empty()) {
        cout << "  Invoice " << id << " not found.\n";
        return;
    }
    const Invoice before = inv;   // kept to show old -> new values
    cout << "\nCurrent data:\n";
    printInvoice(inv);
    cout << "\nThis is an administrative CORRECTION, not a payment "
            "(payments: menu 8).\n"
         << "Type a new value or press Enter to keep the current one.\n";

    string s = toUpper(readLine("Type (P/S) [" + inv.type + "]: "));
    if (s == "P" || s == TYPE_PURCHASE) inv.type = TYPE_PURCHASE;
    else if (s == "S" || s == TYPE_SALES) inv.type = TYPE_SALES;
    else if (!s.empty()) cout << "  Unknown type, kept " << inv.type << ".\n";

    s = toUpper(readLine("Party ID [" + inv.partyID + "]: "));
    if (!s.empty()) inv.partyID = s;

    s = readLine("Date [" + inv.date + "]: ");
    if (!s.empty()) inv.date = s;

    double v;
    while (true) {
        s = readLine("Total amount [" + money(inv.totalAmount) + "]: ");
        if (s.empty()) break;
        if (parseDouble(s, v)) { inv.totalAmount = v; break; }
        cout << "  Please enter a number.\n";
    }
    while (true) {
        s = readLine("Paid amount [" + money(inv.paidAmount) + "]: ");
        if (s.empty()) break;
        if (parseDouble(s, v)) { inv.paidAmount = v; break; }
        cout << "  Please enter a number.\n";
    }

    // Approved D5: show old -> new values and confirm before saving.
    // (Validation, the remaining amount and the Undo record are the
    //  InvoiceManager's job; nothing is changed if the user says no.)
    bool changed = false;
    cout << "\nChanges:\n";
    if (inv.type != before.type) {
        cout << "  Type        : " << before.type << " -> " << inv.type << "\n"; changed = true;
    }
    if (inv.partyID != before.partyID) {
        cout << "  Party ID    : " << before.partyID << " -> " << inv.partyID << "\n"; changed = true;
    }
    if (inv.date != before.date) {
        cout << "  Date        : " << before.date << " -> " << inv.date << "\n"; changed = true;
    }
    if (inv.totalAmount != before.totalAmount) {
        cout << "  Total amount: " << money(before.totalAmount) << " -> "
             << money(inv.totalAmount) << "\n"; changed = true;
    }
    if (inv.paidAmount != before.paidAmount) {
        cout << "  Paid amount : " << money(before.paidAmount) << " -> "
             << money(inv.paidAmount) << "\n"; changed = true;
    }
    if (changed) {
        cout << "  (the remaining amount will be recalculated automatically)\n";
        if (!readYesNo("Save this correction? (y/n): ")) {
            cout << "  Cancelled. Nothing was changed.\n";
            return;
        }
    } else {
        cout << "  (none)\n";   // InvoiceManager rejects a no-op edit
    }

    bool ok = mgr.editInvoice(inv);
    printResult(ok, mgr.getLastMessage());
}

// Deletion is allowed only for fully paid invoices (InvoiceManager checks).
static void deleteInvoiceUI(InvoiceManager& mgr) {
    cout << "\n--- Delete Invoice ---\n";
    string id = toUpper(readNonEmpty("Invoice ID to delete: "));
    Invoice inv = mgr.findInvoice(id);
    if (inv.invoiceID.empty()) {
        cout << "  Invoice " << id << " not found.\n";
        return;
    }
    cout << "\n";
    printInvoice(inv);
    if (!readYesNo("\nDelete this invoice? (y/n): ")) {
        cout << "  Cancelled. Nothing was changed.\n";
        return;
    }
    bool ok = mgr.deleteInvoice(id);
    printResult(ok, mgr.getLastMessage());
}

static void undoUI(InvoiceManager& mgr) {
    cout << "\n--- Undo Last Correction ---\n";
    bool ok = mgr.undoLastCorrection();
    printResult(ok, mgr.getLastMessage());
}

static void suppliersUI(InvoiceManager& mgr) {
    while (true) {
        cout << "\n--- Manage Suppliers ---\n"
             << "1. Add supplier\n"
             << "2. Remove supplier\n"
             << "3. Search supplier\n"
             << "4. Display all suppliers\n"
             << "0. Back\n";
        int c = readChoice("Choice: ", 0, 4);
        if (c == 0) return;

        if (c == 1) {
            Supplier s;
            s.supplierID = toUpper(readNonEmpty("Supplier ID (e.g. SUP-01): "));
            s.name       = readNonEmpty("Name: ");
            s.phone      = readNonEmpty("Phone: ");
            bool ok = mgr.addSupplier(s);
            printResult(ok, mgr.getLastMessage());
        } else if (c == 2) {
            string id = toUpper(readNonEmpty("Supplier ID to remove: "));
            bool ok = mgr.removeSupplier(id);
            printResult(ok, mgr.getLastMessage());
        } else if (c == 3) {
            string id = toUpper(readNonEmpty("Supplier ID: "));
            Supplier s = mgr.findSupplier(id);
            if (s.supplierID.empty()) cout << "  Supplier " << id << " not found.\n";
            else                      printSupplier(s);
        } else {
            mgr.displaySuppliers();
        }
    }
}

static void pendingUI(InvoiceManager& mgr) {
    cout << "\n--- Pending Invoices (oldest first) ---\n";
    mgr.showPendingInvoices();
}

// Records one payment for the OLDEST pending invoice (front of the queue).
static void processNextUI(InvoiceManager& mgr) {
    cout << "\n--- Process Next Pending Invoice (payment) ---\n";
    Invoice next = mgr.nextPendingInvoice();
    if (next.invoiceID.empty()) {
        cout << "  No pending invoices.\n";
        return;
    }
    cout << "Next in line:\n";
    printInvoice(next);

    PaymentMethod method;
    while (true) {
        string m = toUpper(readLine("Payment method (C = CASH, E = ELECTRONIC): "));
        if (m == "C" || m == "CASH")       { method = PAYMENT_CASH;       break; }
        if (m == "E" || m == "ELECTRONIC") { method = PAYMENT_ELECTRONIC; break; }
        cout << "  Choose C or E.\n";
    }
    // Zero / negative / too-large amounts are rejected by InvoiceManager.
    double amount = readAmount("Amount (EGP): ");

    bool ok = mgr.processPendingInvoice(amount, method);
    printResult(ok, mgr.getLastMessage());
    if (ok) {
        cout << "\nReceipt:\n";
        printReceipt(mgr.getLastReceipt());
    }
}

static void reportsUI(InvoiceManager& mgr) {
    while (true) {
        cout << "\n--- Reports ---\n"
             << "1. Summary and system status\n"
             << "2. All invoices sorted by ID (BST inorder)\n"
             << "3. Tree traversals (BST preorder + postorder)\n"
             << "4. Outstanding balances (Merge Sort)\n"
             << "0. Back\n";
        int c = readChoice("Choice: ", 0, 4);
        if (c == 0) return;
        cout << "\n";
        if (c == 1) {
            mgr.showReports();
        } else if (c == 2) {
            mgr.showAllInvoices();
        } else if (c == 3) {
            cout << "Preorder (Root-Left-Right):\n";
            mgr.showInvoicesPreorder();
            cout << "\nPostorder (Left-Right-Root):\n";
            mgr.showInvoicesPostorder();
        } else {
            mgr.showAlgorithmReport();
        }
    }
}

// -------------------------------- main -------------------------------

int main() {
    InvoiceManager mgr;

    while (true) {
        cout << "\n=============================================\n"
             << "   GARMENT FACTORY  |  INVOICE PROCESSING DESK\n"
             << "=============================================\n"
             << "MAIN MENU\n"
             << "1. Add new invoice\n"
             << "2. Search invoice by ID\n"
             << "3. Edit invoice\n"
             << "4. Delete invoice\n"
             << "5. Undo last correction\n"
             << "6. Manage suppliers\n"
             << "7. View pending invoices\n"
             << "8. Process next pending invoice (payment)\n"
             << "9. Reports\n"
             << "0. Exit\n";

        int choice = readChoice("Choice: ", 0, 9);
        switch (choice) {
            case 1: addInvoiceUI(mgr);    break;
            case 2: searchInvoiceUI(mgr); break;
            case 3: editInvoiceUI(mgr);   break;
            case 4: deleteInvoiceUI(mgr); break;
            case 5: undoUI(mgr);          break;
            case 6: suppliersUI(mgr);     continue;  // has its own Back option
            case 7: pendingUI(mgr);       break;
            case 8: processNextUI(mgr);   break;
            case 9: reportsUI(mgr);       continue;
            case 0:
                cout << "Goodbye!\n";
                return 0;
        }
        waitForEnter();
    }
}
