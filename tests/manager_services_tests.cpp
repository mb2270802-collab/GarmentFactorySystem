#include "test_utils.h"
#include "../include/invoice_manager.h"
#include <limits>

static Invoice inv(const std::string& id, const std::string& type, const std::string& party, double total, double paid) {
    Invoice x;
    x.invoiceID = id; x.type = type; x.partyID = party;
    x.totalAmount = total; x.paidAmount = paid; x.remainingAmount = total - paid;
    x.date = "2026-11-20";
    return x;
}

static Invoice sales(const std::string& id, double total, double paid) { return inv(id, TYPE_SALES, "CUST-01", total, paid); }

static Supplier sup(const std::string& id, const std::string& name = "Cairo Cotton Co.", const std::string& phone = "01001234567") {
    Supplier s; s.supplierID = id; s.name = name; s.phone = phone; return s;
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
        CHECK(!m.processPendingInvoice(100, PAYMENT_CASH) && receiptEmpty(m) && !m.getLastMessage().empty(),
              "IM-18 process with empty queue rejected; lastReceipt unchanged; message set");
    }

    {
        InvoiceManager m; setupAB(m);
        Invoice a = m.findInvoice("INV-001");
        CHECK(!m.processPendingInvoice(0, PAYMENT_CASH), "IM-19 amount 0 rejected");
        CHECK(!m.processPendingInvoice(-50, PAYMENT_ELECTRONIC), "IM-19 negative amount rejected");
        CHECK(sameInv(m.findInvoice("INV-001"), a) && pendingOrder(m) == "INV-001,INV-002," && receiptEmpty(m) && !m.undoLastCorrection(),
              "IM-19 invoice, queue, receipt and undo stack unchanged");
    }

    {
        InvoiceManager m; setupAB(m);
        Invoice a = m.findInvoice("INV-001");
        CHECK(!m.processPendingInvoice(8000, PAYMENT_ELECTRONIC), "IM-21 electronic payment above the balance rejected");
        CHECK(sameInv(m.findInvoice("INV-001"), a) && pendingOrder(m) == "INV-001,INV-002," && receiptEmpty(m) && !m.undoLastCorrection(),
              "IM-21 invoice, queue, receipt and undo stack unchanged");
    }

    {
        InvoiceManager m; setupAB(m);
        CHECK(m.processPendingInvoice(2000, PAYMENT_CASH) && near(m.findInvoice("INV-001").paidAmount, 7000) &&
              near(m.findInvoice("INV-001").remainingAmount, 5000), "IM-22 cash 2000 accepted: paid 7000, balance 5000");
        CHECK(near(m.getLastReceipt().amountApplied, 2000) && near(m.getLastReceipt().changeReturned, 0) && !m.getLastReceipt().fullyPaid,
              "IM-22 receipt: applied 2000, change 0, not fully paid");
        CHECK(pendingOrder(m) == "INV-002,INV-001,", "IM-22 partially paid invoice moved to the REAR");
        CHECK(m.undoLastCorrection() && !m.undoLastCorrection(), "IM-22 exactly one undo record");
    }

    {
        InvoiceManager m; setupAB(m);
        CHECK(m.processPendingInvoice(7000, PAYMENT_ELECTRONIC) && std::fabs(m.findInvoice("INV-001").remainingAmount) < MONEY_EPS &&
              m.getLastReceipt().fullyPaid, "IM-24 exact electronic payment accepted: invoice Paid");
        CHECK(pendingOrder(m) == "INV-002,", "IM-24 Paid invoice removed from the queue");
    }

    {
        InvoiceManager m; setupAB(m);
        Invoice before = m.findInvoice("INV-001");
        m.processPendingInvoice(2000, PAYMENT_CASH);
        PaymentReceipt r = m.getLastReceipt();
        CHECK(m.undoLastCorrection() && sameInv(m.findInvoice("INV-001"), before), "IM-26 undo of the payment restores every field");
        CHECK(pendingOrder(m) == "INV-002,INV-001," && !m.undoLastCorrection(), "IM-26 invoice stays at the rear; undo stack empty again");
        CHECK(sameReceipt(m.getLastReceipt(), r), "IM-26 undo does not change lastReceipt");
    }

    {
        InvoiceManager m; setupAB(m);
        CHECK(m.nextPendingInvoice().invoiceID == "INV-001", "IM-27 front is INV-001");
        m.processPendingInvoice(1000, PAYMENT_CASH);
        CHECK(m.nextPendingInvoice().invoiceID == "INV-002", "IM-27 front becomes INV-002 after a partial payment");
    }

    {
        InvoiceManager m;
        m.addSupplier(sup("SUP-01"));
        m.addInvoice(inv("INV-001", TYPE_PURCHASE, "SUP-01", 5000, 0));
        CHECK(!m.removeSupplier("SUP-01") && m.findSupplier("SUP-01").supplierID == "SUP-01",
              "IM-29 supplier used by an invoice cannot be removed");
    }

    {
        InvoiceManager m;
        m.addSupplier(sup("SUP-01")); m.addSupplier(sup("SUP-02", "Nile Threads"));
        m.addInvoice(inv("INV-001", TYPE_PURCHASE, "SUP-01", 5000, 0));
        Invoice e = m.findInvoice("INV-001"); e.partyID = "SUP-02";
        CHECK(m.editInvoice(e), "IM-30 setup: INV-001 moved from SUP-01 to SUP-02 (snapshot keeps SUP-01)");
        CHECK(!m.removeSupplier("SUP-01") && m.findSupplier("SUP-01").supplierID == "SUP-01",
              "IM-30 SUP-01 used only by the undo history cannot be removed");
        CHECK(m.undoLastCorrection() && m.findInvoice("INV-001").partyID == "SUP-01" && !m.undoLastCorrection(),
              "IM-30 undo stack unchanged: one snapshot, undo restores SUP-01");
    }

    {
        InvoiceManager m;
        m.addSupplier(sup("SUP-01")); m.addSupplier(sup("SUP-02", "Nile Threads"));
        CHECK(m.removeSupplier("SUP-02") && m.findSupplier("SUP-02").supplierID.empty() && m.findSupplier("SUP-01").supplierID == "SUP-01",
              "IM-31 unused supplier removed, the other one kept");
        CHECK(!m.removeSupplier("SUP-02"), "IM-31 removing it again fails");
        m.addSupplier(sup("SUP-03", "Delta Buttons"));
        m.addInvoice(sales("INV-001", 1000, 0));
        m.addInvoice(sales("INV-002", 2000, 0));
        Invoice e1 = m.findInvoice("INV-001"); e1.totalAmount = 1100; m.editInvoice(e1);
        Invoice e2 = m.findInvoice("INV-002"); e2.totalAmount = 2200; m.editInvoice(e2);
        CHECK(m.removeSupplier("SUP-03"), "IM-31 unused supplier removed while 2 undo snapshots exist");
        bool order = m.undoLastCorrection() && near(m.findInvoice("INV-002").totalAmount, 2000) && near(m.findInvoice("INV-001").totalAmount, 1100);
        CHECK(order && m.undoLastCorrection() && near(m.findInvoice("INV-001").totalAmount, 1000),
              "IM-31 undo order kept after the history scan (INV-002 first, then INV-001)");
    }

    {
        InvoiceManager m;
        CHECK(m.addSupplier(sup("SUP-01")), "IM-32 first supplier accepted");
        CHECK(!m.addSupplier(sup("SUP-01", "Another Name")) && m.findSupplier("SUP-01").name == "Cairo Cotton Co.",
              "IM-32 duplicate ID rejected, original kept");
        CHECK(!m.addSupplier(sup("", "No ID")) && !m.addSupplier(sup("SUP-03", "")) && !m.addSupplier(sup("SUP-04", "X", "")) &&
              m.findSupplier("SUP-03").supplierID.empty(), "IM-32 empty ID, name or phone rejected");
    }

    {
        InvoiceManager m;
        m.addSupplier(sup("SUP-01"));
        m.addInvoice(sales("INV-001", 12000, 5000));
        m.addInvoice(sales("INV-002", 3000, 3000));
        m.addInvoice(inv("INV-003", TYPE_PURCHASE, "SUP-01", 4500, 1000));
        m.processPendingInvoice(500, PAYMENT_CASH);
        capStart(); m.showReports(); std::string r = capStop();
        CHECK(has(r, "15000.00") && has(r, "4500.00"), "IM-33 total SALES 15000.00 and total PURCHASE 4500.00 shown");
        CHECK(has(r, "6500.00") && has(r, "3500.00"), "IM-33 receivables 6500.00 and payables 3500.00 shown");
        CHECK(has(r, "INV-001"), "IM-33 latest undo snapshot ID shown");
        CHECK(!has(r, "15000.000") && !has(r, "4500.000") && !has(r, "6500.000") && !has(r, "3500.000"),
              "IM-33 money printed with exactly two decimals");
        CHECK(!has(r, "No invoices") && !has(r, "Queue is empty") && !has(r, "No suppliers") && !has(r, "Nothing to undo"),
              "IM-33 no empty-state messages when data exists");
    }

    {
        InvoiceManager m;
        capStart(); m.showReports(); std::string r1 = capStop();
        CHECK(has(r1, "No invoices") && has(r1, "Queue is empty") && has(r1, "No suppliers") && has(r1, "Nothing to undo"),
              "IM-34 Report 1 shows all four empty-state messages");
        capStart(); m.showAllInvoices(); m.showInvoicesPreorder(); m.showInvoicesPostorder(); std::string r23 = capStop();
        capStart(); m.showAlgorithmReport(); std::string r4 = capStop();
        CHECK(has(r23, "No invoices") && !has(r23, "INV-"), "IM-34 Reports 2 and 3 print 'No invoices'");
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
        CHECK(idsFrom(r4) == "INV-002,INV-003,INV-001,INV-004,", "IM-35 Report 4: largest balance first, Paid last");
        capStart(); m.showAllInvoices(); std::string r2 = capStop();
        CHECK(idsFrom(r2) == "INV-001,INV-002,INV-003,INV-004,", "IM-35 Report 2 afterwards still sorted by ID");
    }

    {
        InvoiceManager m; setupAB(m);
        CHECK(m.processPendingInvoice(10000, PAYMENT_CASH), "IM-45 cash 10000 on a balance of 7000 accepted");
        const PaymentReceipt& c = m.getLastReceipt();
        CHECK(c.invoiceID == "INV-001" && c.method == PAYMENT_CASH && near(c.amountReceived, 10000) &&
              near(c.amountApplied, 7000) && near(c.changeReturned, 3000), "IM-45 cash receipt: received 10000, applied 7000, change 3000");
        CHECK(near(c.remainingBefore, 7000) && near(c.remainingAfter, 0) && c.fullyPaid &&
              near(m.findInvoice("INV-001").paidAmount, 12000) && pendingOrder(m) == "INV-002,",
              "IM-45 invoice Paid, paid never exceeds total, removed from the queue");
        CHECK(m.processPendingInvoice(1500, PAYMENT_ELECTRONIC), "IM-45 electronic 1500 on B accepted");
        const PaymentReceipt& e = m.getLastReceipt();
        CHECK(e.invoiceID == "INV-002" && e.method == PAYMENT_ELECTRONIC && near(e.amountReceived, 1500) &&
              near(e.amountApplied, 1500) && near(e.changeReturned, 0) && near(e.remainingBefore, 4000) &&
              near(e.remainingAfter, 2500) && !e.fullyPaid, "IM-45 electronic receipt: applied 1500, no change, balance 4000 -> 2500");
    }

    {
        InvoiceManager m; setupAB(m);
        m.processPendingInvoice(2000, PAYMENT_CASH);
        PaymentReceipt saved = m.getLastReceipt();
        Invoice b = m.findInvoice("INV-002");
        CHECK(!m.processPendingInvoice(0, PAYMENT_CASH), "IM-46 amount 0 rejected after an earlier successful payment");
        CHECK(sameReceipt(m.getLastReceipt(), saved) && sameInv(m.findInvoice("INV-002"), b) && pendingOrder(m) == "INV-002,INV-001,",
              "IM-46 lastReceipt is still the earlier one; invoice and queue unchanged");
        CHECK(m.undoLastCorrection() && near(m.findInvoice("INV-001").remainingAmount, 7000), "IM-46 next undo is the successful payment");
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

        CHECK(!m.processPendingInvoice(nan, PAYMENT_CASH) && m.getLastMessage() == "Invalid amount." && unchangedSince(m, a, b, q, r),
              "IM-52 NaN rejected with 'Invalid amount.', nothing changed");
        CHECK(!m.processPendingInvoice(inf, PAYMENT_CASH) && m.getLastMessage() == "Invalid amount." && unchangedSince(m, a, b, q, r),
              "IM-52 +infinity rejected with 'Invalid amount.', nothing changed");
        CHECK(!m.processPendingInvoice(-inf, PAYMENT_ELECTRONIC) && m.getLastMessage() == "Invalid amount." && unchangedSince(m, a, b, q, r),
              "IM-52 -infinity rejected with 'Invalid amount.', nothing changed");
        CHECK(m.undoLastCorrection() && near(m.findInvoice("INV-001").remainingAmount, 7000) && !m.undoLastCorrection(),
              "IM-52 no undo record added: the only one is the earlier cash 2000");
    }

    {
        InvoiceManager m; setupAB(m);
        m.processPendingInvoice(2000, PAYMENT_CASH);
        Invoice a = m.findInvoice("INV-001"), b = m.findInvoice("INV-002");
        std::string q = pendingOrder(m);
        PaymentReceipt r = m.getLastReceipt();
        CHECK(!m.processPendingInvoice(1000, static_cast<PaymentMethod>(99)) && m.getLastMessage() == "Invalid payment method.",
              "IM-54 invalid payment method rejected with the correct message");
        CHECK(unchangedSince(m, a, b, q, r), "IM-54 invoices, queue and lastReceipt unchanged");
        CHECK(m.undoLastCorrection() && near(m.findInvoice("INV-001").remainingAmount, 7000) && !m.undoLastCorrection(),
              "IM-54 no undo record added: the earlier payment is still the only one");
    }

    {
        InvoiceManager m; setupAB(m);
        m.processPendingInvoice(2000, PAYMENT_CASH);
        Invoice a = m.findInvoice("INV-001"), b = m.findInvoice("INV-002");
        std::string q = pendingOrder(m);
        PaymentReceipt r = m.getLastReceipt();
        CHECK(!m.processPendingInvoice(std::numeric_limits<double>::max(), PAYMENT_CASH) && m.getLastMessage() == "Invalid amount.",
              "IM-55 DBL_MAX cash payment rejected with 'Invalid amount.'");
        CHECK(unchangedSince(m, a, b, q, r), "IM-55 invoices, queue and lastReceipt unchanged");
        CHECK(m.undoLastCorrection() && near(m.findInvoice("INV-001").remainingAmount, 7000) && !m.undoLastCorrection(),
              "IM-55 no undo record added: the earlier payment is still the only one");
    }

    return testSummary();
}
