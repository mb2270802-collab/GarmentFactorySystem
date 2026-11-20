// =====================================================================
//  models.h  -  Shared data models
//  CS212 Data Structures - Project #66: Invoice Processing Desk
//  (Children's Garment Factory)
//
//  OWNER: Mostafa Mohamed (Team Leader).
//  RULE : Every module depends on these structs. Do NOT add, remove
//         or rename a field without a team meeting.
//         (PaymentMethod / PaymentReceipt added by approved decision C7.)
// =====================================================================
#ifndef MODELS_H
#define MODELS_H

#include <string>
#include <iostream>
#include <iomanip>

using std::string;

// Allowed values for Invoice::type (always stored in UPPERCASE)
const string TYPE_PURCHASE = "PURCHASE"; // factory buys materials (fabric, thread...) from a supplier
const string TYPE_SALES    = "SALES";    // factory sells finished kids' garments to a customer

// Invoice ID format (approved): "INV-" followed by exactly 3 digits,
// e.g. "INV-001" ... "INV-999". Unique across PURCHASE and SALES.
// Checked by InvoiceManager (main.cpp only converts to UPPERCASE).
const string INVOICE_ID_PREFIX = "INV-";
const int    INVOICE_ID_DIGITS = 3;

// Money rule (approved): every computed amount is rounded to 2 decimals,
// and any amount whose absolute value is below MONEY_EPS counts as 0.
// An invoice is "Paid" when its remainingAmount counts as 0
// (there is no separate status field).
const double MONEY_EPS = 0.005;

struct Invoice {
    string invoiceID;        // unique key, e.g. "INV-001"  (the BST key)
    string type;             // "PURCHASE" or "SALES"
    string partyID;          // supplierID (PURCHASE) or customer ID (SALES)
    double totalAmount;      // full invoice value in EGP, must be >= 0
    double paidAmount;       // amount paid so far, 0 <= paid <= total
    double remainingAmount;  // ALWAYS total - paid (computed by InvoiceManager only)
    string date;             // "YYYY-MM-DD"
};

struct Supplier {
    string supplierID;       // unique key, e.g. "SUP-01"
    string name;             // e.g. "Cairo Cotton Co."
    string phone;            // e.g. "01001234567"
};

// ---------------------------------------------------------------------
//  Payments (approved C7). Added AFTER the two original structs;
//  Invoice and Supplier are unchanged.
// ---------------------------------------------------------------------

enum PaymentMethod {
    PAYMENT_CASH,            // amount received MAY exceed the balance -> change returned
    PAYMENT_ELECTRONIC       // amount MUST NOT exceed the balance
};

// Result of ONE successful payment. InvoiceManager keeps only the latest
// receipt (no payment history is stored).
struct PaymentReceipt {
    string        invoiceID;
    PaymentMethod method;
    double        amountReceived;   // physically received / sent
    double        amountApplied;    // part applied to the invoice balance (never > balance)
    double        changeReturned;   // amountReceived - amountApplied (cash only, else 0)
                                    //   SALES:    factory returns it to the CUSTOMER
                                    //   PURCHASE: SUPPLIER returns it to the FACTORY
    double        remainingBefore;  // balance before this payment
    double        remainingAfter;   // balance after this payment
    bool          fullyPaid;        // true -> invoice is Paid and left the Queue
};

// ---------------------------------------------------------------------
//  Display helpers (NOT part of the data model).
//  Shared so every module prints invoices/suppliers the same way.
// ---------------------------------------------------------------------

// Prints the column titles of the invoice table.
inline void printInvoiceTableHeader() {
    std::cout << std::left
              << std::setw(10) << "ID"      << std::setw(10) << "Type"
              << std::setw(10) << "Party"   << std::right
              << std::setw(12) << "Total"   << std::setw(12) << "Paid"
              << std::setw(12) << "Remaining" << "  "
              << std::left  << "Date" << "\n"
              << std::string(80, '-') << "\n";
}

// Prints one invoice as one table row (use after printInvoiceTableHeader()).
inline void printInvoiceRow(const Invoice& inv) {
    std::cout << std::fixed << std::setprecision(2) << std::left
              << std::setw(10) << inv.invoiceID << std::setw(10) << inv.type
              << std::setw(10) << inv.partyID   << std::right
              << std::setw(12) << inv.totalAmount
              << std::setw(12) << inv.paidAmount
              << std::setw(12) << inv.remainingAmount << "  "
              << std::left  << inv.date << "\n";
}

// Prints one invoice in detail (one field per line), e.g. after a search.
inline void printInvoice(const Invoice& inv) {
    std::cout << std::fixed << std::setprecision(2)
              << "  Invoice ID : " << inv.invoiceID       << "\n"
              << "  Type       : " << inv.type            << "\n"
              << "  Party ID   : " << inv.partyID         << "\n"
              << "  Date       : " << inv.date            << "\n"
              << "  Total      : " << inv.totalAmount     << " EGP\n"
              << "  Paid       : " << inv.paidAmount      << " EGP\n"
              << "  Remaining  : " << inv.remainingAmount << " EGP\n";
}

// Prints a payment receipt (after a successful payment).
inline void printReceipt(const PaymentReceipt& r) {
    std::cout << std::fixed << std::setprecision(2)
              << "  Invoice ID      : " << r.invoiceID << "\n"
              << "  Method          : " << (r.method == PAYMENT_CASH ? "CASH" : "ELECTRONIC") << "\n"
              << "  Amount received : " << r.amountReceived  << " EGP\n"
              << "  Amount applied  : " << r.amountApplied   << " EGP\n"
              << "  Change returned : " << r.changeReturned  << " EGP\n"
              << "  Balance before  : " << r.remainingBefore << " EGP\n"
              << "  Balance after   : " << r.remainingAfter  << " EGP\n"
              << "  Status          : " << (r.fullyPaid ? "PAID (removed from queue)"
                                                        : "PARTIALLY PAID (moved to rear of queue)")
              << "\n";
}

// Prints one supplier on one line.
inline void printSupplier(const Supplier& s) {
    std::cout << std::left
              << std::setw(10) << s.supplierID
              << std::setw(30) << s.name
              << s.phone << "\n";
}

#endif // MODELS_H
