#include "test_utils.h"
#include "../include/invoice_manager.h"
#include <cmath>
#include <limits>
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

static std::string pendingOrder(InvoiceManager& m) {
    capStart(); m.showPendingInvoices(); std::string text = capStop();
    std::string::size_type p = text.find("Next to process:");
    if (p == std::string::npos) return "";
    p = text.find('\n', p);
    return p == std::string::npos ? "" : idsFrom(text, p);
}

static bool has(const std::string& text, const std::string& part) { return text.find(part) != std::string::npos; }

static bool unchangedSince(InvoiceManager& m, const Invoice& a, const Invoice& b, const std::string& q, const PaymentReceipt& r) {
    return sameInv(m.findInvoice("INV-001"), a) && sameInv(m.findInvoice("INV-002"), b) &&
           pendingOrder(m) == q && sameReceipt(m.getLastReceipt(), r);
}

static void setupAB(InvoiceManager& m) {
    m.addInvoice(sales("INV-001", 12000, 5000));
    m.addInvoice(sales("INV-002", 4000, 0));
}

int main() {
    std::cout << "=== manager_services_tests (InvoiceManager Part B) ===\n";

    {
        InvoiceManager m;
        CHECK(m.nextPendingInvoice().invoiceID.empty(), "IM-18 nextPendingInvoice on empty queue: empty ID");
        CHECK(!m.processPendingInvoice(100, PAYMENT_CASH), "IM-18 process with empty queue returns false");
        CHECK(receiptEmpty(m) && !m.getLastMessage().empty(), "IM-18 lastReceipt unchanged; message set");
    }

    {
        InvoiceManager m; setupAB(m);
        Invoice a = m.findInvoice("INV-001");
        CHECK(!m.processPendingInvoice(0, PAYMENT_CASH), "IM-19 amount 0 rejected");
        CHECK(sameInv(m.findInvoice("INV-001"), a), "IM-19 balance unchanged");
        CHECK(pendingOrder(m) == "INV-001,INV-002,", "IM-19 queue order unchanged");
        CHECK(receiptEmpty(m), "IM-19 receipt unchanged");
        CHECK(!m.undoLastCorrection(), "IM-19 no undo record left");
    }

    {
        InvoiceManager m; setupAB(m);
        Invoice a = m.findInvoice("INV-001");
        CHECK(!m.processPendingInvoice(-50, PAYMENT_ELECTRONIC), "IM-20 negative amount rejected");
        CHECK(sameInv(m.findInvoice("INV-001"), a) && pendingOrder(m) == "INV-001,INV-002,", "IM-20 invoice and queue unchanged");
        CHECK(receiptEmpty(m) && !m.undoLastCorrection(), "IM-20 receipt and undo stack unchanged");
    }

    {
        InvoiceManager m;
        m.addInvoice(sales("INV-001", 1000, 0));
        m.addInvoice(sales("INV-002", 2000, 0));
        m.addInvoice(sales("INV-003", 3000, 0));
        Invoice a = m.findInvoice("INV-001");
        CHECK(!m.processPendingInvoice(1500, PAYMENT_ELECTRONIC), "IM-21 electronic overpayment rejected");
        CHECK(sameInv(m.findInvoice("INV-001"), a) && pendingOrder(m) == "INV-001,INV-002,INV-003,", "IM-21 invoice and queue unchanged");
        CHECK(receiptEmpty(m) && !m.undoLastCorrection(), "IM-21 receipt and undo stack unchanged");
    }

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



    {
        InvoiceManager m; setupAB(m);
        CHECK(m.processPendingInvoice(2000, PAYMENT_ELECTRONIC), "IM-23 electronic partial payment accepted");
        CHECK(near(m.findInvoice("INV-001").remainingAmount, 5000), "IM-23 remaining balance is 5000");
        CHECK(near(m.getLastReceipt().amountApplied, 2000) &&
              near(m.getLastReceipt().changeReturned, 0), "IM-23 applied amount and change are correct");
        CHECK(pendingOrder(m) == "INV-002,INV-001,", "IM-23 partially paid invoice moves to the rear");
    }

    {
        InvoiceManager m; setupAB(m);
        CHECK(m.processPendingInvoice(10000, PAYMENT_CASH), "IM-25 cash overpayment accepted");
        const PaymentReceipt& r = m.getLastReceipt();
        CHECK(near(r.amountApplied, 7000) && near(r.changeReturned, 3000),
              "IM-25 applied amount and cash change are correct");
        CHECK(std::fabs(m.findInvoice("INV-001").remainingAmount) < MONEY_EPS &&
              near(m.findInvoice("INV-001").paidAmount, 12000),
              "IM-25 invoice is fully paid without exceeding its total");
        CHECK(pendingOrder(m) == "INV-002,", "IM-25 fully paid invoice is removed from the queue");
    }

    {
        InvoiceManager m; setupAB(m);
        CHECK(m.processPendingInvoice(7000, PAYMENT_ELECTRONIC), "IM-24 exact electronic payment accepted");
        CHECK(std::fabs(m.findInvoice("INV-001").remainingAmount) < MONEY_EPS, "IM-24 invoice Paid");
        CHECK(pendingOrder(m) == "INV-002,", "IM-24 removed from the queue");
        CHECK(m.getLastReceipt().fullyPaid, "IM-24 receipt fullyPaid = true");
    }



    {
        InvoiceManager m;
        m.addInvoice(sales("INV-001", 7000, 0));
        m.addInvoice(sales("INV-002", 4000, 0));
        m.addInvoice(sales("INV-003", 3000, 0));
        Invoice before = m.findInvoice("INV-001");
        m.processPendingInvoice(2000, PAYMENT_CASH);
        PaymentReceipt r = m.getLastReceipt();
        CHECK(m.undoLastCorrection(), "IM-26 undo of the payment accepted");
        CHECK(sameInv(m.findInvoice("INV-001"), before), "IM-26 balance back to 7000 (all fields restored)");
        CHECK(pendingOrder(m) == "INV-002,INV-003,INV-001,", "IM-26 invoice remains at the rear (F5)");
        CHECK(!m.undoLastCorrection(), "IM-26 undo stack back to its previous size (empty)");
        CHECK(sameReceipt(m.getLastReceipt(), r), "IM-26 undo does not change lastReceipt");
    }

    {
        InvoiceManager m; setupAB(m);
        CHECK(m.nextPendingInvoice().invoiceID == "INV-001", "IM-27 front is INV-001");
        m.processPendingInvoice(1000, PAYMENT_CASH);
        CHECK(m.nextPendingInvoice().invoiceID == "INV-002", "IM-27 front becomes INV-002");
        CHECK(pendingOrder(m) == "INV-002,INV-001,", "IM-27 INV-001 is now last");
    }

    {
        InvoiceManager m;
        m.addSupplier(sup("SUP-01"));
        m.addInvoice(inv("INV-001", TYPE_PURCHASE, "SUP-01", 5000, 0));
        CHECK(!m.removeSupplier("SUP-01"), "IM-29 supplier referenced by an invoice cannot be removed");
        CHECK(m.findSupplier("SUP-01").supplierID == "SUP-01", "IM-29 supplier still registered");
    }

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

    {
        InvoiceManager m;
        m.addSupplier(sup("SUP-01")); m.addSupplier(sup("SUP-02", "Nile Threads"));
        CHECK(m.removeSupplier("SUP-02"), "IM-31 unused supplier removed");
        CHECK(m.findSupplier("SUP-02").supplierID.empty(), "IM-31 SUP-02 no longer found");
        CHECK(m.findSupplier("SUP-01").supplierID == "SUP-01", "IM-31 SUP-01 still there");
        CHECK(!m.removeSupplier("SUP-02"), "IM-31 removing it again fails");
        m.addSupplier(sup("SUP-03", "Delta Buttons"));
        m.addInvoice(sales("INV-001", 1000, 0));
        m.addInvoice(sales("INV-002", 2000, 0));
        Invoice e1 = m.findInvoice("INV-001"); e1.totalAmount = 1100; m.editInvoice(e1);
        Invoice e2 = m.findInvoice("INV-002"); e2.totalAmount = 2200; m.editInvoice(e2);
        CHECK(m.removeSupplier("SUP-03"), "IM-31 unused supplier removed while 2 undo snapshots exist");
        CHECK(m.undoLastCorrection() && near(m.findInvoice("INV-002").totalAmount, 2000) && near(m.findInvoice("INV-001").totalAmount, 1100),
              "IM-31 undo stack order kept: first undo restores the NEWER snapshot (INV-002)");
        CHECK(m.undoLastCorrection() && near(m.findInvoice("INV-001").totalAmount, 1000), "IM-31 second undo restores INV-001");
    }

    {
        InvoiceManager m;
        CHECK(m.addSupplier(sup("SUP-01")), "IM-32 first supplier accepted");
        CHECK(!m.addSupplier(sup("SUP-01", "Another Name")), "IM-32 duplicate ID rejected");
        CHECK(m.findSupplier("SUP-01").name == "Cairo Cotton Co.", "IM-32 original kept");
        CHECK(!m.addSupplier(sup("SUP-03", "")) && m.findSupplier("SUP-03").supplierID.empty(), "IM-32 empty name rejected");
        CHECK(!m.addSupplier(sup("", "No ID")), "IM-32 empty ID rejected");
    }

    {
        InvoiceManager m;
        m.addSupplier(sup("SUP-01"));
        m.addInvoice(sales("INV-001", 12000, 5000));
        m.addInvoice(sales("INV-002", 3000, 3000));
        m.addInvoice(inv("INV-003", TYPE_PURCHASE, "SUP-01", 4500, 1000));
        m.processPendingInvoice(500, PAYMENT_CASH);
        capStart(); m.showReports(); std::string r = capStop();
        CHECK(has(r, "15000.00") && has(r, "4500.00") &&
              has(r, "6500.00") && has(r, "3500.00"),
              "IM-33 report totals are correct");
        CHECK(!has(r, "15000.000") && !has(r, "4500.000") &&
              !has(r, "6500.000") && !has(r, "3500.000"),
              "IM-33 report money uses two decimals");
        CHECK(has(r, "INV-001") && !has(r, "No invoices") &&
              !has(r, "Queue is empty") && !has(r, "No suppliers") &&
              !has(r, "Nothing to undo"),
              "IM-33 report shows current data without empty-state messages");
    }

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

    {
        InvoiceManager m;
        m.addInvoice(sales("INV-001", 600, 100));
        m.addInvoice(sales("INV-002", 9000, 0));
        m.addInvoice(sales("INV-003", 1200, 0));
        m.addInvoice(sales("INV-004", 700, 700));
        capStart(); m.showAlgorithmReport(); std::string r4 = capStop();
        CHECK(idsFrom(r4, 0) == "INV-002,INV-003,INV-001,INV-004,", "IM-35 Report 4: largest balance first, Paid last");
        capStart(); m.showAllInvoices(); std::string r2 = capStop();
        CHECK(idsFrom(r2, 0) == "INV-001,INV-002,INV-003,INV-004,", "IM-35 Report 2 afterwards still sorted by ID");
    }

    {
        InvoiceManager m;
        m.addSupplier(sup("SUP-01"));
        m.addInvoice(inv("INV-001", TYPE_PURCHASE, "SUP-01", 12000, 5000));
        CHECK(m.processPendingInvoice(7500, PAYMENT_CASH), "IM-39 cash 7500 on a PURCHASE accepted");
        const PaymentReceipt& r = m.getLastReceipt();
        CHECK(near(r.amountApplied, 7000) && near(r.changeReturned, 500) && r.fullyPaid, "IM-39 applied 7000, change 500, fully paid");
        CHECK(std::fabs(m.findInvoice("INV-001").remainingAmount) < MONEY_EPS && pendingOrder(m) == "", "IM-39 Paid and out of the queue");
    }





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

    {
        InvoiceManager m;
        m.addInvoice(sales("INV-001", 7000, 0));
        m.addInvoice(sales("INV-002", 4000, 0));
        m.addInvoice(sales("INV-003", 3000, 0));
        CHECK(m.processPendingInvoice(10000, PAYMENT_CASH), "IM-45 cash 10000 on A accepted");
        const PaymentReceipt& c = m.getLastReceipt();
        CHECK(c.invoiceID == "INV-001" && c.method == PAYMENT_CASH, "IM-45 cash: invoiceID and method");
        CHECK(near(c.amountReceived, 10000) && near(c.amountApplied, 7000) && near(c.changeReturned, 3000), "IM-45 cash: received 10000, applied 7000, change 3000");
        CHECK(near(c.remainingBefore, 7000) && near(c.remainingAfter, 0) && c.fullyPaid &&
              near(m.findInvoice("INV-001").paidAmount, 7000), "IM-45 cash: fully paid without exceeding total");
        CHECK(pendingOrder(m) == "INV-002,INV-003,", "IM-45 paid invoice removed from queue");
        CHECK(m.processPendingInvoice(1500, PAYMENT_ELECTRONIC), "IM-45 electronic 1500 on B accepted");
        const PaymentReceipt& e = m.getLastReceipt();
        CHECK(e.invoiceID == "INV-002" && e.method == PAYMENT_ELECTRONIC, "IM-45 electronic: invoiceID and method");
        CHECK(near(e.amountReceived, 1500) && near(e.amountApplied, 1500) && near(e.changeReturned, 0), "IM-45 electronic: received = applied = 1500, change 0");
        CHECK(near(e.remainingBefore, 4000) && near(e.remainingAfter, 2500) && !e.fullyPaid, "IM-45 electronic: before 4000, after 2500, not fully paid");
        CHECK(pendingOrder(m) == "INV-003,INV-002,", "IM-45 partial electronic payment moves B to the rear");
    }

    {
        InvoiceManager m; setupAB(m);
        m.processPendingInvoice(2000, PAYMENT_CASH);
        PaymentReceipt saved = m.getLastReceipt();
        Invoice b = m.findInvoice("INV-002");
        CHECK(!m.processPendingInvoice(0, PAYMENT_CASH), "IM-46 amount 0 rejected");
        CHECK(!m.processPendingInvoice(99999, PAYMENT_ELECTRONIC), "IM-46 electronic overpayment rejected");
        CHECK(sameReceipt(m.getLastReceipt(), saved), "IM-46 lastReceipt still the earlier successful one (every field)");
        CHECK(sameInv(m.findInvoice("INV-002"), b) && pendingOrder(m) == "INV-002,INV-001,", "IM-46 invoice and queue unchanged");
        CHECK(m.undoLastCorrection() && near(m.findInvoice("INV-001").remainingAmount, 7000), "IM-46 next undo is the successful payment");
    }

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

    {
        InvoiceManager m;
        m.addInvoice(sales("INV-001", 1000, 0));
        m.addInvoice(sales("INV-002", 9000, 0));
        m.addInvoice(sales("INV-003", 500, 500));
        m.processPendingInvoice(300, PAYMENT_CASH);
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

    {
        InvoiceManager m; setupAB(m);
        m.processPendingInvoice(2000, PAYMENT_CASH);
        Invoice a = m.findInvoice("INV-001"), b = m.findInvoice("INV-002");
        std::string q = pendingOrder(m);
        PaymentReceipt r = m.getLastReceipt();
        const double nan = std::numeric_limits<double>::quiet_NaN();
        const double inf = std::numeric_limits<double>::infinity();

        CHECK(!m.processPendingInvoice(nan, PAYMENT_CASH), "IM-52 NaN cash rejected");
        CHECK(m.getLastMessage() == "Invalid amount.", "IM-52 NaN cash message is 'Invalid amount.'");
        CHECK(unchangedSince(m, a, b, q, r), "IM-52 NaN cash: balances, queue order and lastReceipt unchanged");

        CHECK(!m.processPendingInvoice(nan, PAYMENT_ELECTRONIC), "IM-52 NaN electronic rejected");
        CHECK(m.getLastMessage() == "Invalid amount.", "IM-52 NaN electronic message is 'Invalid amount.'");
        CHECK(unchangedSince(m, a, b, q, r), "IM-52 NaN electronic: balances, queue order and lastReceipt unchanged");

        CHECK(!m.processPendingInvoice(inf, PAYMENT_CASH), "IM-52 +infinity cash rejected");
        CHECK(m.getLastMessage() == "Invalid amount.", "IM-52 +infinity cash message is 'Invalid amount.'");
        CHECK(unchangedSince(m, a, b, q, r), "IM-52 +infinity cash: balances, queue order and lastReceipt unchanged");

        CHECK(!m.processPendingInvoice(inf, PAYMENT_ELECTRONIC), "IM-52 +infinity electronic rejected");
        CHECK(m.getLastMessage() == "Invalid amount.", "IM-52 +infinity electronic message is 'Invalid amount.'");
        CHECK(unchangedSince(m, a, b, q, r), "IM-52 +infinity electronic: balances, queue order and lastReceipt unchanged");

        CHECK(!m.processPendingInvoice(-inf, PAYMENT_CASH), "IM-52 -infinity cash rejected");
        CHECK(m.getLastMessage() == "Invalid amount.", "IM-52 -infinity cash message is 'Invalid amount.'");
        CHECK(unchangedSince(m, a, b, q, r), "IM-52 -infinity cash: balances, queue order and lastReceipt unchanged");

        CHECK(!m.processPendingInvoice(-inf, PAYMENT_ELECTRONIC), "IM-52 -infinity electronic rejected");
        CHECK(m.getLastMessage() == "Invalid amount.", "IM-52 -infinity electronic message is 'Invalid amount.'");
        CHECK(unchangedSince(m, a, b, q, r), "IM-52 -infinity electronic: balances, queue order and lastReceipt unchanged");

        CHECK(m.undoLastCorrection() && near(m.findInvoice("INV-001").remainingAmount, 7000),
              "IM-52 undo stack unchanged: next undo is the earlier cash 2000 (INV-001 back to balance 7000)");
        CHECK(!m.undoLastCorrection(), "IM-52 undo stack unchanged: no undo record added by the rejected payments");
    }

    {
        InvoiceManager m; setupAB(m);
        CHECK(m.processPendingInvoice(2000, PAYMENT_CASH), "IM-54 setup: earlier valid payment accepted");

        Invoice a = m.findInvoice("INV-001"), b = m.findInvoice("INV-002");
        std::string q = pendingOrder(m);
        PaymentReceipt r = m.getLastReceipt();

        PaymentMethod invalidMethod = static_cast<PaymentMethod>(99);

        CHECK(!m.processPendingInvoice(1000, invalidMethod), "IM-54 invalid payment method rejected");
        CHECK(m.getLastMessage() == "Invalid payment method.", "IM-54 invalid payment method message is correct");
        CHECK(unchangedSince(m, a, b, q, r), "IM-54 invoices, queue and lastReceipt unchanged");

        CHECK(m.undoLastCorrection() && near(m.findInvoice("INV-001").remainingAmount, 7000),
              "IM-54 undo stack unchanged: earlier valid payment is still undoable");
        CHECK(!m.undoLastCorrection(), "IM-54 rejected payment added no undo record");
    }



    {
        InvoiceManager m; setupAB(m);
        CHECK(m.processPendingInvoice(2000, PAYMENT_CASH), "IM-55 setup: earlier valid payment accepted");

        Invoice a = m.findInvoice("INV-001"), b = m.findInvoice("INV-002");
        std::string q = pendingOrder(m);
        PaymentReceipt r = m.getLastReceipt();

        const double huge = std::numeric_limits<double>::max();

        CHECK(!m.processPendingInvoice(huge, PAYMENT_CASH), "IM-55 DBL_MAX cash payment rejected");
        CHECK(m.getLastMessage().find("cannot exceed 1000000000.00") != std::string::npos, "IM-55 DBL_MAX message is 'Invalid amount.'");
        CHECK(unchangedSince(m, a, b, q, r), "IM-55 invoices, queue and lastReceipt unchanged");

        CHECK(m.undoLastCorrection() && near(m.findInvoice("INV-001").remainingAmount, 7000),
              "IM-55 undo stack unchanged: earlier valid payment is still undoable");
        CHECK(!m.undoLastCorrection(), "IM-55 rejected payment added no undo record");
    }

    return testSummary();
}
