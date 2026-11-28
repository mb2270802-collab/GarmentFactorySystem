// manager_services_tests.cpp  -  OWNER: Hala Mohamed (InvoiceManager Part B: payments, suppliers, views, reports)
// Case IDs match tests/TEST_CASES.md (record the actual result there).
// Compile command: see tests/README.md (links BOTH manager parts and all modules).
//
// How the tests observe state through the PUBLIC interface only:
//  - Queue order : pendingOrder() reads showPendingInvoices() - the IDs printed after the
//                  "Next to process: <ID>" line. Empty queue -> "".
//  - Undo stack  : no public size(). "Undo stack unchanged" is proved by behavior: the next
//                  undoLastCorrection() must undo the last SUCCESSFUL change (or return false).
// Cross-part: every case uses addInvoice (Part A) for setup; IM-26, IM-30, IM-40, IM-41,
// IM-46 and IM-48 also use undoLastCorrection / editInvoice (Part A).
#include "test_utils.h"
#include "../include/invoice_manager.h"
#include <cmath>
#include <sstream>

static Invoice inv(const std::string& id, const std::string& type, const std::string& party, double total, double paid) {
    Invoice x;
    x.invoiceID = id; x.type = type; x.partyID = party;
    x.totalAmount = total; x.paidAmount = paid; x.remainingAmount = total - paid;
    x.date = "2026-11-20";
    return x;
}

static Invoice sales(const std::string& id, double total, double paid) { return inv(id, TYPE_SALES, "CUST-01", total, paid); }

static Supplier sup(const std::string& id, const std::string& name = "Cairo Cotton Co.") {
    Supplier s; s.supplierID = id; s.name = name; s.phone = "01001234567"; return s;
}

static bool near(double a, double b) { return std::fabs(a - b) < 1e-6; }

static bool sameInv(const Invoice& a, const Invoice& b) {
    return a.invoiceID == b.invoiceID && a.type == b.type && a.partyID == b.partyID &&
           near(a.totalAmount, b.totalAmount) && near(a.paidAmount, b.paidAmount) &&
           near(a.remainingAmount, b.remainingAmount) && a.date == b.date;
}

static bool sameReceipt(const PaymentReceipt& a, const PaymentReceipt& b) {
    return a.invoiceID == b.invoiceID && a.method == b.method && near(a.amountReceived, b.amountReceived) &&
           near(a.amountApplied, b.amountApplied) && near(a.changeReturned, b.changeReturned) &&
           near(a.remainingBefore, b.remainingBefore) && near(a.remainingAfter, b.remainingAfter) &&
           a.fullyPaid == b.fullyPaid;
}

static bool receiptEmpty(const InvoiceManager& m) {
    const PaymentReceipt& r = m.getLastReceipt();
    return r.invoiceID.empty() && near(r.amountReceived, 0) && near(r.amountApplied, 0) && near(r.changeReturned, 0);
}

// --- output capture (std::cout redirected into a string) ---
static std::ostringstream g_buf;
static std::streambuf* g_old = 0;
static void capStart() { g_buf.str(""); g_buf.clear(); g_old = std::cout.rdbuf(g_buf.rdbuf()); }
static std::string capStop() { std::cout.rdbuf(g_old); return g_buf.str(); }

static std::string idsFrom(const std::string& text, std::string::size_type from) {
    std::string result;
    for (std::string::size_type p = text.find("INV-", from); p != std::string::npos; p = text.find("INV-", p + 4))
        if (p + 7 <= text.size()) result += text.substr(p, 7) + ",";
    return result;
}

// Queue order as "INV-001,INV-002," read from showPendingInvoices().
static std::string pendingOrder(InvoiceManager& m) {
    capStart(); m.showPendingInvoices(); std::string text = capStop();
    std::string::size_type p = text.find("Next to process:");
    if (p == std::string::npos) return "";
    p = text.find('\n', p);
    return p == std::string::npos ? "" : idsFrom(text, p);
}

static bool has(const std::string& text, const std::string& part) { return text.find(part) != std::string::npos; }

// A (12000/5000 -> balance 7000) and B (4000/0) as SALES; queue A,B.
static void setupAB(InvoiceManager& m) {
    m.addInvoice(sales("INV-001", 12000, 5000));
    m.addInvoice(sales("INV-002", 4000, 0));
}

int main() {
    std::cout << "=== manager_services_tests (InvoiceManager Part B) ===\n";

    // IM-18 [Empty] processPendingInvoice with an empty queue
    {
        InvoiceManager m;
        CHECK(m.nextPendingInvoice().invoiceID.empty(), "IM-18 nextPendingInvoice on empty queue: empty ID");
        CHECK(!m.processPendingInvoice(100, PAYMENT_CASH), "IM-18 process with empty queue returns false");
        CHECK(receiptEmpty(m) && !m.getLastMessage().empty(), "IM-18 lastReceipt unchanged; message set");
    }

    // IM-19 [Invalid] pay amount 0 (cash) -> rejected; nothing changes
    {
        InvoiceManager m; setupAB(m);
        Invoice a = m.findInvoice("INV-001");
        CHECK(!m.processPendingInvoice(0, PAYMENT_CASH), "IM-19 amount 0 rejected");
        CHECK(sameInv(m.findInvoice("INV-001"), a), "IM-19 balance unchanged");
        CHECK(pendingOrder(m) == "INV-001,INV-002,", "IM-19 queue order unchanged");
        CHECK(receiptEmpty(m), "IM-19 receipt unchanged");
        CHECK(!m.undoLastCorrection(), "IM-19 no undo record left");
    }

    // IM-20 [Invalid] pay amount -50 (electronic) -> rejected; nothing changes
    {
        InvoiceManager m; setupAB(m);
        Invoice a = m.findInvoice("INV-001");
        CHECK(!m.processPendingInvoice(-50, PAYMENT_ELECTRONIC), "IM-20 negative amount rejected");
        CHECK(sameInv(m.findInvoice("INV-001"), a) && pendingOrder(m) == "INV-001,INV-002,", "IM-20 invoice and queue unchanged");
        CHECK(receiptEmpty(m) && !m.undoLastCorrection(), "IM-20 receipt and undo stack unchanged");
    }

    // IM-21 [Invalid] electronic 8000 on balance 7000 -> rejected (atomic)
    {
        InvoiceManager m; setupAB(m);
        Invoice a = m.findInvoice("INV-001");
        CHECK(!m.processPendingInvoice(8000, PAYMENT_ELECTRONIC), "IM-21 electronic overpayment rejected");
        CHECK(sameInv(m.findInvoice("INV-001"), a) && pendingOrder(m) == "INV-001,INV-002,", "IM-21 invoice and queue unchanged");
        CHECK(receiptEmpty(m) && !m.undoLastCorrection(), "IM-21 receipt and undo stack unchanged");
    }

    // IM-22 [Normal] cash 2000 on balance 7000
    {
        InvoiceManager m; setupAB(m);
        CHECK(m.processPendingInvoice(2000, PAYMENT_CASH), "IM-22 cash 2000 accepted");
        Invoice a = m.findInvoice("INV-001");
        CHECK(near(a.paidAmount, 7000) && near(a.remainingAmount, 5000), "IM-22 balance 5000 (paid 7000)");
        const PaymentReceipt& r = m.getLastReceipt();
        CHECK(near(r.amountApplied, 2000) && near(r.changeReturned, 0), "IM-22 applied 2000, change 0");
        CHECK(pendingOrder(m) == "INV-002,INV-001,", "IM-22 partially paid invoice moved to the REAR");
        CHECK(m.undoLastCorrection() && !m.undoLastCorrection(), "IM-22 exactly one undo record");
    }

    // IM-23 [Normal] electronic 2000 on balance 7000
    {
        InvoiceManager m; setupAB(m);
        CHECK(m.processPendingInvoice(2000, PAYMENT_ELECTRONIC), "IM-23 electronic 2000 accepted");
        CHECK(near(m.findInvoice("INV-001").remainingAmount, 5000), "IM-23 balance 5000");
        CHECK(near(m.getLastReceipt().amountApplied, 2000) && near(m.getLastReceipt().changeReturned, 0), "IM-23 applied 2000, no change");
        CHECK(pendingOrder(m) == "INV-002,INV-001,", "IM-23 moved to the rear");
    }

    // IM-24 [Normal] electronic 7000 on balance 7000 -> Paid
    {
        InvoiceManager m; setupAB(m);
        CHECK(m.processPendingInvoice(7000, PAYMENT_ELECTRONIC), "IM-24 exact electronic payment accepted");
        CHECK(std::fabs(m.findInvoice("INV-001").remainingAmount) < MONEY_EPS, "IM-24 invoice Paid");
        CHECK(pendingOrder(m) == "INV-002,", "IM-24 removed from the queue");
        CHECK(m.getLastReceipt().fullyPaid, "IM-24 receipt fullyPaid = true");
    }

    // IM-25 [Normal] cash 10000 on balance 7000 -> applied 7000, change 3000, Paid
    {
        InvoiceManager m; setupAB(m);
        CHECK(m.processPendingInvoice(10000, PAYMENT_CASH), "IM-25 cash overpayment accepted");
        const PaymentReceipt& r = m.getLastReceipt();
        CHECK(near(r.amountApplied, 7000) && near(r.changeReturned, 3000), "IM-25 applied 7000, change 3000");
        CHECK(std::fabs(m.findInvoice("INV-001").remainingAmount) < MONEY_EPS && near(m.findInvoice("INV-001").paidAmount, 12000),
              "IM-25 Paid; paid never exceeds total");
        CHECK(pendingOrder(m) == "INV-002,", "IM-25 removed from the queue");
    }

    // IM-26 [Integration] after the IM-22 payment: undo
    {
        InvoiceManager m; setupAB(m);
        Invoice before = m.findInvoice("INV-001");
        m.processPendingInvoice(2000, PAYMENT_CASH);
        PaymentReceipt r = m.getLastReceipt();
        CHECK(m.undoLastCorrection(), "IM-26 undo of the payment accepted");
        CHECK(sameInv(m.findInvoice("INV-001"), before), "IM-26 balance back to 7000 (all fields restored)");
        CHECK(pendingOrder(m) == "INV-002,INV-001,", "IM-26 invoice in the queue at the rear (F5)");
        CHECK(!m.undoLastCorrection(), "IM-26 undo stack back to its previous size (empty)");
        CHECK(sameReceipt(m.getLastReceipt(), r), "IM-26 undo does not change lastReceipt");
    }

    // IM-27 [Integration] INV-001 then INV-002 pending; partial payment on the front
    {
        InvoiceManager m; setupAB(m);
        CHECK(m.nextPendingInvoice().invoiceID == "INV-001", "IM-27 front is INV-001");
        m.processPendingInvoice(1000, PAYMENT_CASH);
        CHECK(m.nextPendingInvoice().invoiceID == "INV-002", "IM-27 front becomes INV-002");
        CHECK(pendingOrder(m) == "INV-002,INV-001,", "IM-27 INV-001 is now last");
    }

    // IM-29 [Invalid] remove SUP-01 used by an active PURCHASE
    {
        InvoiceManager m;
        m.addSupplier(sup("SUP-01"));
        m.addInvoice(inv("INV-001", TYPE_PURCHASE, "SUP-01", 5000, 0));
        CHECK(!m.removeSupplier("SUP-01"), "IM-29 supplier referenced by an invoice cannot be removed");
        CHECK(m.findSupplier("SUP-01").supplierID == "SUP-01", "IM-29 supplier still registered");
    }

    // IM-30 [Invalid] supplier referenced only by an UNDO snapshot cannot be removed
    {
        InvoiceManager m;
        m.addSupplier(sup("SUP-01")); m.addSupplier(sup("SUP-02", "Nile Threads"));
        m.addInvoice(inv("INV-001", TYPE_PURCHASE, "SUP-01", 5000, 0));
        Invoice e = m.findInvoice("INV-001"); e.partyID = "SUP-02";
        CHECK(m.editInvoice(e), "IM-30 setup: INV-001 moved from SUP-01 to SUP-02 (snapshot keeps SUP-01)");
        CHECK(!m.removeSupplier("SUP-01"), "IM-30 SUP-01 still referenced by the undo history -> rejected");
        CHECK(m.findSupplier("SUP-01").supplierID == "SUP-01", "IM-30 SUP-01 still registered");
        CHECK(m.undoLastCorrection() && m.findInvoice("INV-001").partyID == "SUP-01", "IM-30 undo stack top unchanged (undo restores SUP-01)");
        CHECK(!m.undoLastCorrection(), "IM-30 undo stack size unchanged (it held exactly one snapshot)");
    }

    // IM-31 [Normal] remove an unused supplier
    {
        InvoiceManager m;
        m.addSupplier(sup("SUP-01")); m.addSupplier(sup("SUP-02", "Nile Threads"));
        CHECK(m.removeSupplier("SUP-02"), "IM-31 unused supplier removed");
        CHECK(m.findSupplier("SUP-02").supplierID.empty(), "IM-31 SUP-02 no longer found");
        CHECK(m.findSupplier("SUP-01").supplierID == "SUP-01", "IM-31 SUP-01 still there");
        CHECK(!m.removeSupplier("SUP-02"), "IM-31 removing it again fails");
        // removeSupplier inspects the undo history: afterwards the Stack must be IDENTICAL (same order)
        m.addSupplier(sup("SUP-03", "Delta Buttons"));
        m.addInvoice(sales("INV-001", 1000, 0));
        m.addInvoice(sales("INV-002", 2000, 0));
        Invoice e1 = m.findInvoice("INV-001"); e1.totalAmount = 1100; m.editInvoice(e1);   // snapshot 1 (older)
        Invoice e2 = m.findInvoice("INV-002"); e2.totalAmount = 2200; m.editInvoice(e2);   // snapshot 2 (newer, top)
        CHECK(m.removeSupplier("SUP-03"), "IM-31 unused supplier removed while 2 undo snapshots exist");
        CHECK(m.undoLastCorrection() && near(m.findInvoice("INV-002").totalAmount, 2000) && near(m.findInvoice("INV-001").totalAmount, 1100),
              "IM-31 undo stack order kept: first undo restores the NEWER snapshot (INV-002)");
        CHECK(m.undoLastCorrection() && near(m.findInvoice("INV-001").totalAmount, 1000), "IM-31 second undo restores INV-001");
    }

    // IM-32 [Invalid] add supplier with duplicate ID / empty fields
    {
        InvoiceManager m;
        CHECK(m.addSupplier(sup("SUP-01")), "IM-32 first supplier accepted");
        CHECK(!m.addSupplier(sup("SUP-01", "Another Name")), "IM-32 duplicate ID rejected");
        CHECK(m.findSupplier("SUP-01").name == "Cairo Cotton Co.", "IM-32 original kept");
        CHECK(!m.addSupplier(sup("SUP-03", "")) && m.findSupplier("SUP-03").supplierID.empty(), "IM-32 empty name rejected");
        CHECK(!m.addSupplier(sup("", "No ID")), "IM-32 empty ID rejected");
    }

    // IM-33 [Integration] Report 1 after a scenario: totals, receivables, payables, latest undo ID
    {
        InvoiceManager m;
        m.addSupplier(sup("SUP-01"));
        m.addInvoice(sales("INV-001", 12000, 5000));                          // receivable 7000
        m.addInvoice(sales("INV-002", 3000, 3000));                           // Paid
        m.addInvoice(inv("INV-003", TYPE_PURCHASE, "SUP-01", 4500, 1000));    // payable 3500
        m.processPendingInvoice(500, PAYMENT_CASH);                           // INV-001 -> 6500; undo record INV-001
        capStart(); m.showReports(); std::string r = capStop();
        CHECK(has(r, "15000.00"), "IM-33 total SALES 15000.00 shown");
        CHECK(has(r, "4500.00"), "IM-33 total PURCHASE 4500.00 shown");
        CHECK(has(r, "6500.00"), "IM-33 receivables 6500.00 shown");
        CHECK(has(r, "3500.00"), "IM-33 payables 3500.00 shown");
        CHECK(has(r, "INV-001"), "IM-33 latest undo snapshot ID shown");
        CHECK(!has(r, "15000.000") && !has(r, "4500.000") && !has(r, "6500.000") && !has(r, "3500.000"),
              "IM-33 money printed with exactly two decimals (H3)");
        CHECK(!has(r, "No invoices") && !has(r, "Queue is empty") && !has(r, "No suppliers") && !has(r, "Nothing to undo"),
              "IM-33 no empty-state messages when data exists");
    }

    // IM-34 [Empty] all 4 reports on an empty system
    {
        InvoiceManager m;
        capStart(); m.showReports(); std::string r1 = capStop();
        CHECK(has(r1, "No invoices") && has(r1, "Queue is empty") && has(r1, "No suppliers") && has(r1, "Nothing to undo"),
              "IM-34 Report 1 shows all four empty-state messages");
        capStart(); m.showAllInvoices(); std::string r2 = capStop();
        capStart(); m.showInvoicesPreorder(); m.showInvoicesPostorder(); std::string r3 = capStop();
        capStart(); m.showAlgorithmReport(); std::string r4 = capStop();
        CHECK(has(r2, "No invoices"), "IM-34 Report 2 prints 'No invoices'");
        CHECK(has(r3, "No invoices"), "IM-34 Report 3 prints 'No invoices'");
        CHECK(!r4.empty() && !has(r4, "INV-"), "IM-34 Report 4 prints a message and no invoice rows");
        capStart(); m.showPendingInvoices(); std::string pv = capStop();
        CHECK(!pv.empty() && !has(pv, "Next to process"), "IM-34 pending view prints an empty-queue message");
    }

    // IM-35 [Algorithm] Report 4 (Merge Sort) then Report 2: the BST is untouched
    {
        InvoiceManager m;
        m.addInvoice(sales("INV-001", 600, 100));     // balance 500
        m.addInvoice(sales("INV-002", 9000, 0));      // balance 9000
        m.addInvoice(sales("INV-003", 1200, 0));      // balance 1200
        m.addInvoice(sales("INV-004", 700, 700));     // Paid (0)
        capStart(); m.showAlgorithmReport(); std::string r4 = capStop();
        CHECK(idsFrom(r4, 0) == "INV-002,INV-003,INV-001,INV-004,", "IM-35 Report 4: largest balance first, Paid last");
        capStart(); m.showAllInvoices(); std::string r2 = capStop();
        CHECK(idsFrom(r2, 0) == "INV-001,INV-002,INV-003,INV-004,", "IM-35 Report 2 afterwards still sorted by ID");
    }

    // IM-39 [Normal] PURCHASE, balance 7000, cash 7500 -> applied 7000, change 500 (D4)
    {
        InvoiceManager m;
        m.addSupplier(sup("SUP-01"));
        m.addInvoice(inv("INV-001", TYPE_PURCHASE, "SUP-01", 12000, 5000));
        CHECK(m.processPendingInvoice(7500, PAYMENT_CASH), "IM-39 cash 7500 on a PURCHASE accepted");
        const PaymentReceipt& r = m.getLastReceipt();
        CHECK(near(r.amountApplied, 7000) && near(r.changeReturned, 500) && r.fullyPaid, "IM-39 applied 7000, change 500, fully paid");
        CHECK(std::fabs(m.findInvoice("INV-001").remainingAmount) < MONEY_EPS && pendingOrder(m) == "", "IM-39 Paid and out of the queue");
    }

    // IM-40 [Invalid] queue A,B,C; electronic overpayment on A -> nothing changes (atomic)
    {
        InvoiceManager m;
        m.addInvoice(sales("INV-001", 1000, 0));
        m.addInvoice(sales("INV-002", 2000, 0));
        m.addInvoice(sales("INV-003", 3000, 0));
        Invoice a = m.findInvoice("INV-001");
        CHECK(!m.processPendingInvoice(1500, PAYMENT_ELECTRONIC), "IM-40 electronic overpayment rejected");
        CHECK(pendingOrder(m) == "INV-001,INV-002,INV-003,", "IM-40 queue still A, B, C in the same order");
        CHECK(sameInv(m.findInvoice("INV-001"), a), "IM-40 invoice unchanged");
        CHECK(receiptEmpty(m) && !m.undoLastCorrection(), "IM-40 lastReceipt and undo stack unchanged");
    }

    // IM-41 [Integration] after a partial payment on A (queue B,C,A): undo -> A restored, queue B,C,A
    {
        InvoiceManager m;
        m.addInvoice(sales("INV-001", 1000, 0));
        m.addInvoice(sales("INV-002", 2000, 0));
        m.addInvoice(sales("INV-003", 3000, 0));
        Invoice a = m.findInvoice("INV-001");
        m.processPendingInvoice(400, PAYMENT_CASH);
        CHECK(pendingOrder(m) == "INV-002,INV-003,INV-001,", "IM-41 after partial payment: B, C, A");
        CHECK(m.undoLastCorrection() && sameInv(m.findInvoice("INV-001"), a), "IM-41 undo restores A's balance");
        CHECK(pendingOrder(m) == "INV-002,INV-003,INV-001,", "IM-41 A stays at the rear (D3/F5)");
    }

    // IM-45 [Normal] every PaymentReceipt field, cash and electronic
    {
        InvoiceManager m; setupAB(m);   // A balance 7000, B balance 4000
        CHECK(m.processPendingInvoice(10000, PAYMENT_CASH), "IM-45 cash 10000 on A accepted");
        const PaymentReceipt& c = m.getLastReceipt();
        CHECK(c.invoiceID == "INV-001" && c.method == PAYMENT_CASH, "IM-45 cash: invoiceID and method");
        CHECK(near(c.amountReceived, 10000) && near(c.amountApplied, 7000) && near(c.changeReturned, 3000), "IM-45 cash: received 10000, applied 7000, change 3000");
        CHECK(near(c.remainingBefore, 7000) && near(c.remainingAfter, 0) && c.fullyPaid, "IM-45 cash: before 7000, after 0, fullyPaid");
        CHECK(m.processPendingInvoice(1500, PAYMENT_ELECTRONIC), "IM-45 electronic 1500 on B accepted");
        const PaymentReceipt& e = m.getLastReceipt();
        CHECK(e.invoiceID == "INV-002" && e.method == PAYMENT_ELECTRONIC, "IM-45 electronic: invoiceID and method");
        CHECK(near(e.amountReceived, 1500) && near(e.amountApplied, 1500) && near(e.changeReturned, 0), "IM-45 electronic: received = applied = 1500, change 0");
        CHECK(near(e.remainingBefore, 4000) && near(e.remainingAfter, 2500) && !e.fullyPaid, "IM-45 electronic: before 4000, after 2500, not fully paid");
    }

    // IM-46 [Invalid] a rejected payment after a successful one keeps the previous receipt
    {
        InvoiceManager m; setupAB(m);
        m.processPendingInvoice(2000, PAYMENT_CASH);            // success: queue B, A
        PaymentReceipt saved = m.getLastReceipt();
        Invoice b = m.findInvoice("INV-002");
        CHECK(!m.processPendingInvoice(0, PAYMENT_CASH), "IM-46 amount 0 rejected");
        CHECK(!m.processPendingInvoice(99999, PAYMENT_ELECTRONIC), "IM-46 electronic overpayment rejected");
        CHECK(sameReceipt(m.getLastReceipt(), saved), "IM-46 lastReceipt still the earlier successful one (every field)");
        CHECK(sameInv(m.findInvoice("INV-002"), b) && pendingOrder(m) == "INV-002,INV-001,", "IM-46 invoice and queue unchanged");
        CHECK(m.undoLastCorrection() && near(m.findInvoice("INV-001").remainingAmount, 7000), "IM-46 next undo is the successful payment");
    }

    // IM-47 [Normal] Report 3 prints the correct preorder and postorder
    {
        InvoiceManager m;
        m.addInvoice(sales("INV-002", 200, 0));
        m.addInvoice(sales("INV-001", 100, 0));
        m.addInvoice(sales("INV-003", 300, 0));
        capStart(); m.showInvoicesPreorder(); std::string pre = capStop();
        capStart(); m.showInvoicesPostorder(); std::string post = capStop();
        CHECK(idsFrom(pre, 0) == "INV-002,INV-001,INV-003,", "IM-47 preorder 002, 001, 003");
        CHECK(idsFrom(post, 0) == "INV-001,INV-003,INV-002,", "IM-47 postorder 001, 003, 002");
    }

    // IM-48 [Integration] running every report does not change the BST, the Queue order or the Stack
    {
        InvoiceManager m;
        m.addInvoice(sales("INV-001", 1000, 0));
        m.addInvoice(sales("INV-002", 9000, 0));
        m.addInvoice(sales("INV-003", 500, 500));
        m.processPendingInvoice(300, PAYMENT_CASH);   // queue INV-002, INV-001; one undo record
        Invoice a = m.findInvoice("INV-001"), b = m.findInvoice("INV-002"), c = m.findInvoice("INV-003");
        std::string q = pendingOrder(m);
        PaymentReceipt r = m.getLastReceipt();
        capStart();
        m.showReports(); m.showAllInvoices(); m.showInvoicesPreorder(); m.showInvoicesPostorder(); m.showAlgorithmReport();
        capStop();
        CHECK(sameInv(m.findInvoice("INV-001"), a) && sameInv(m.findInvoice("INV-002"), b) && sameInv(m.findInvoice("INV-003"), c),
              "IM-48 every invoice unchanged (Report 4 sorted a copy)");
        CHECK(pendingOrder(m) == q && q == "INV-002,INV-001,", "IM-48 queue order unchanged");
        CHECK(sameReceipt(m.getLastReceipt(), r), "IM-48 lastReceipt unchanged");
        CHECK(m.undoLastCorrection() && near(m.findInvoice("INV-001").remainingAmount, 1000), "IM-48 undo stack intact (payment still undoable)");
    }

    return testSummary();
}
