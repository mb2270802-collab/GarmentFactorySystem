// =====================================================================
//  invoice_manager.cpp  -  InvoiceManager PART A: invoices, validation, Undo
//  OWNER: Mostafa Mohamed (Team Leader)     Branch: feature/leader-invoices
//
//  STUB created so the project compiles. NOTHING here is implemented:
//  every action fails with STUB_MSG and every query returns "not found".
//  TODO(Mostafa): replace each body with the logic in invoice_manager.h.
//
//  PART B (payments, suppliers, views, reports) is defined in
//  src/invoice_manager_services.cpp (owner: Hala Mohamed).
//  Every InvoiceManager method is defined in EXACTLY ONE of the two files.
//
//  SHARED HELPERS defined here (owner: Mostafa), callable from both parts:
//    validate, isValidInvoiceID, roundMoney, isPaid,
//    isPending, removeFromPending, syncPending
//  Part B must call them, never redefine them.
// =====================================================================
#include "../include/invoice_manager.h"

static const string STUB_MSG = "[STUB] Not implemented yet (InvoiceManager Part A).";

InvoiceManager::InvoiceManager() : lastMessage(""), lastReceipt(PaymentReceipt()) {}

// ---------------- invoices ----------------

bool InvoiceManager::addInvoice(const Invoice& inv) {
    (void)inv;
    lastMessage = STUB_MSG;
    return false;
}

Invoice InvoiceManager::findInvoice(const string& invoiceID) const {
    (void)invoiceID;
    return Invoice();   // invoiceID "" means not found
}

bool InvoiceManager::editInvoice(const Invoice& updated) {
    (void)updated;
    lastMessage = STUB_MSG;
    return false;
}

bool InvoiceManager::deleteInvoice(const string& invoiceID) {
    (void)invoiceID;
    lastMessage = STUB_MSG;
    return false;
}

// ---------------- undo ----------------

bool InvoiceManager::undoLastCorrection() {
    lastMessage = STUB_MSG;
    return false;
}

// ---------------- shared helpers (owner: Mostafa, used by A and B) ----------------

bool InvoiceManager::validate(const Invoice& inv) {
    (void)inv;
    lastMessage = STUB_MSG;
    return false;
}

bool InvoiceManager::isValidInvoiceID(const string& id) const { (void)id; return false; }
double InvoiceManager::roundMoney(double value) const        { return value; }   // TODO: round to 2 decimals
bool InvoiceManager::isPaid(const Invoice& inv) const        { (void)inv; return false; }
bool InvoiceManager::isPending(const string& invoiceID)      { (void)invoiceID; return false; }
void InvoiceManager::removeFromPending(const string& invoiceID) { (void)invoiceID; }
// syncPending - APPROVED behavior (see include/invoice_manager.h):
//   unpaid+absent -> enqueue at rear | unpaid+present -> leave in place |
//   paid+present -> remove | paid+absent -> nothing. Order of others kept.
void InvoiceManager::syncPending(const Invoice& inv)         { (void)inv; }
