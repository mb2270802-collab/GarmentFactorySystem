#ifndef MODELS_H
#define MODELS_H

#include <string>
#include <iostream>
#include <iomanip>

using namespace std;

const string TYPE_PURCHASE = "PURCHASE";
const string TYPE_SALES = "SALES";

const string INVOICE_ID_PREFIX = "INV-";
const int INVOICE_ID_DIGITS = 3;

const double MONEY_EPS = 0.005;

struct Invoice {
    string invoiceID;
    string type;
    string partyID;
    double totalAmount;
    double paidAmount;
    double remainingAmount;
    string date;
};

struct Supplier {
    string supplierID;
    string name;
    string phone;
};

enum PaymentMethod {
    PAYMENT_CASH,
    PAYMENT_ELECTRONIC
};

struct PaymentReceipt {
    string invoiceID;
    PaymentMethod method;
    double amountReceived;
    double amountApplied;
    double changeReturned;
    double remainingBefore;
    double remainingAfter;
    bool fullyPaid;
};

inline void printInvoiceTableHeader() {
    cout << left
         << setw(10) << "ID" << setw(10) << "Type"
         << setw(10) << "Party" << right
         << setw(12) << "Total" << setw(12) << "Paid"
         << setw(12) << "Remaining" << "  "
         << left << "Date" << "\n"
         << string(80, '-') << "\n";
}

inline void printInvoiceRow(const Invoice& inv) {
    cout << fixed << setprecision(2) << left
         << setw(10) << inv.invoiceID << setw(10) << inv.type
         << setw(10) << inv.partyID << right
         << setw(12) << inv.totalAmount
         << setw(12) << inv.paidAmount
         << setw(12) << inv.remainingAmount << "  "
         << left << inv.date << "\n";
}

inline void printInvoice(const Invoice& inv) {
    cout << fixed << setprecision(2)
         << "  Invoice ID : " << inv.invoiceID << "\n"
         << "  Type       : " << inv.type << "\n"
         << "  Party ID   : " << inv.partyID << "\n"
         << "  Date       : " << inv.date << "\n"
         << "  Total      : " << inv.totalAmount << " EGP\n"
         << "  Paid       : " << inv.paidAmount << " EGP\n"
         << "  Remaining  : " << inv.remainingAmount << " EGP\n";
}

inline void printReceipt(const PaymentReceipt& r) {
    cout << fixed << setprecision(2)
         << "  Invoice ID      : " << r.invoiceID << "\n"
         << "  Method          : " << (r.method == PAYMENT_CASH ? "CASH" : "ELECTRONIC") << "\n"
         << "  Amount received : " << r.amountReceived << " EGP\n"
         << "  Amount applied  : " << r.amountApplied << " EGP\n"
         << "  Change returned : " << r.changeReturned << " EGP\n"
         << "  Balance before  : " << r.remainingBefore << " EGP\n"
         << "  Balance after   : " << r.remainingAfter << " EGP\n"
         << "  Status          : " << (r.fullyPaid ? "PAID (removed from queue)"
                                                   : "PARTIALLY PAID (moved to rear of queue)")
         << "\n";
}

inline void printSupplier(const Supplier& s) {
    cout << left
         << setw(10) << s.supplierID
         << setw(30) << s.name
         << s.phone << "\n";
}

#endif
