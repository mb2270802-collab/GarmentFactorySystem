#include "test_utils.h"
#include "../include/invoice_manager.h"

static Invoice inv(const std::string& id, const std::string& type, const std::string& party,
                   double total, double paid, const std::string& date = "2026-11-20") {
    Invoice x;
    x.invoiceID = id; x.type = type; x.partyID = party;
    x.totalAmount = total; x.paidAmount = paid; x.remainingAmount = total - paid;
    x.date = date;
    return x;
}

static Invoice sales(const std::string& id, double total, double paid) { return inv(id, TYPE_SALES, "CUST-01", total, paid); }

static Invoice dated(const std::string& id, const std::string& date) { return inv(id, TYPE_SALES, "CUST-01", 1000, 0, date); }

static Supplier sup(const std::string& id) { Supplier s; s.supplierID = id; s.name = "Cairo Cotton Co."; s.phone = "01001234567"; return s; }

static bool notFound(const InvoiceManager& m, const std::string& id) { return m.findInvoice(id).invoiceID.empty(); }

static std::string pendingOrder(InvoiceManager& m) {
    std::ostringstream buf;
    std::streambuf* old = std::cout.rdbuf(buf.rdbuf());
    m.showPendingInvoices();
    std::cout.rdbuf(old);
    std::string text = buf.str();
    std::string::size_type p = text.find("Next to process:");
    if (p == std::string::npos) return "";
    p = text.find('\n', p);
    return p == std::string::npos ? "" : idsFrom(text, p);
}

static bool receiptEmpty(const InvoiceManager& m) {
    const PaymentReceipt& r = m.getLastReceipt();
    return r.invoiceID.empty() && near(r.amountReceived, 0) && near(r.amountApplied, 0) && near(r.changeReturned, 0);
}

int main() {
    std::cout << "=== integration_tests (InvoiceManager Part A) ===\n";

    {
        InvoiceManager m;
        CHECK(!m.addInvoice(sales("INV-001", -100, 0)) && notFound(m, "INV-001"), "IM-01 negative total rejected, nothing stored");
        CHECK(!m.getLastMessage().empty(), "IM-01 message explains the rejection");
    }

    {
        InvoiceManager m;
        CHECK(!m.addInvoice(sales("INV-001", 1000, -1)) && notFound(m, "INV-001"), "IM-02 negative paid rejected, nothing stored");
    }

    {
        InvoiceManager m;
        CHECK(!m.addInvoice(sales("INV-001", 5000, 6000)) && notFound(m, "INV-001"), "IM-03 paid > total rejected, nothing stored");
    }

    {
        InvoiceManager m;
        Invoice first = sales("INV-001", 1000, 0);
        CHECK(m.addInvoice(first), "IM-04 first add accepted");
        CHECK(!m.addInvoice(sales("INV-001", 9999, 9999)) && sameInv(m.findInvoice("INV-001"), first),
              "IM-04 second add with the same ID rejected, first invoice unchanged");
    }

    {
        InvoiceManager m;
        const char* bad[] = {"INV-1", "INV-0001", "ABC-001", "INV-01A", "INV-000", ""};
        bool allRejected = true;
        for (int i = 0; i < 6; ++i) if (m.addInvoice(sales(bad[i], 1000, 0)) || !notFound(m, bad[i])) allRejected = false;
        CHECK(allRejected, "IM-05 malformed IDs and INV-000 rejected, none stored");
        CHECK(m.addInvoice(sales("INV-001", 1, 0)) && m.addInvoice(sales("INV-999", 1, 0)), "IM-05 boundary IDs INV-001 and INV-999 accepted");
    }

    {
        InvoiceManager m;
        CHECK(!m.addInvoice(inv("INV-001", TYPE_PURCHASE, "SUP-99", 1000, 0)) && notFound(m, "INV-001"),
              "IM-06 PURCHASE with unknown supplier rejected, nothing stored");
    }

    {
        InvoiceManager m;
        CHECK(!m.addInvoice(dated("INV-001", "2026/11/20")), "IM-07 invalid date format rejected");
        CHECK(m.getLastMessage().find("valid Gregorian date") != std::string::npos, "IM-07 message mentions a valid Gregorian date");
        CHECK(!m.addInvoice(inv("INV-003", "RETURN", "CUST-01", 1000, 0)), "IM-07 unknown type rejected");
        CHECK(!m.addInvoice(inv("INV-004", TYPE_SALES, "", 1000, 0)), "IM-07 empty partyID rejected");
        CHECK(!m.addInvoice(dated("INV-005", "2026-02-29")), "IM-07 non-leap February 29 rejected");
        CHECK(!m.addInvoice(dated("INV-007", "2026-04-31")), "IM-07 April 31 rejected");
        CHECK(!m.addInvoice(dated("INV-008", "2026-13-01")), "IM-07 month 13 rejected");
        CHECK(!m.addInvoice(dated("INV-009", "2026-01-00")), "IM-07 day 00 rejected");
        CHECK(!m.addInvoice(dated("INV-010", "0000-01-01")), "IM-07 year 0000 rejected");
        CHECK(!m.addInvoice(dated("INV-013", "1900-02-29")), "IM-07 century non-leap year 1900 rejected");
        CHECK(m.addInvoice(dated("INV-011", "2024-02-29")), "IM-07 leap-year February 29 accepted");
        CHECK(m.addInvoice(dated("INV-012", "2000-02-29")), "IM-07 century leap year 2000 accepted");
        CHECK(m.addInvoice(dated("INV-014", "2026-04-30")), "IM-07 April 30 accepted");
        CHECK(m.addInvoice(dated("INV-015", "2026-12-31")), "IM-07 December 31 accepted");
        CHECK(m.addInvoice(dated("INV-016", "2026-02-28")), "IM-07 non-leap February 28 accepted");
        CHECK(notFound(m, "INV-001") && notFound(m, "INV-003") && notFound(m, "INV-004") && notFound(m, "INV-005") &&
              notFound(m, "INV-007") && notFound(m, "INV-008") && notFound(m, "INV-009") && notFound(m, "INV-010") &&
              notFound(m, "INV-013"), "IM-07 invalid invoices are not stored");
    }

    {
        InvoiceManager m;
        Invoice x = sales("INV-001", 12000, 5000);
        x.remainingAmount = 1;
        CHECK(m.addInvoice(x) && near(m.findInvoice("INV-001").remainingAmount, 7000), "IM-08 remaining recomputed as 7000 (input ignored)");
        Invoice s = m.findInvoice("INV-001");
        CHECK(near(s.totalAmount, 12000) && near(s.paidAmount, 5000) && s.date == "2026-11-20", "IM-08 other fields stored as given");
    }

    {
        InvoiceManager m;
        m.addInvoice(sales("INV-001", 12000, 5000));
        m.addInvoice(sales("INV-002", 3000, 3000));
        CHECK(pendingOrder(m) == "INV-001,", "IM-09 queue holds only the unpaid INV-001");
    }

    {
        InvoiceManager m;
        m.addInvoice(sales("INV-001", 12000, 5000));
        Invoice e = m.findInvoice("INV-001"); e.totalAmount = 15000;
        CHECK(m.editInvoice(e), "IM-10 setup: one real edit (12000 -> 15000)");
        CHECK(!m.editInvoice(m.findInvoice("INV-001")) && !m.getLastMessage().empty(), "IM-10 edit with identical values rejected with a message");
        CHECK(m.undoLastCorrection() && near(m.findInvoice("INV-001").totalAmount, 12000) && !m.undoLastCorrection(),
              "IM-10 the only undo record is the real edit (the rejected edit pushed nothing)");
    }

    {
        InvoiceManager m;
        m.addInvoice(sales("INV-001", 12000, 5000));
        Invoice before = m.findInvoice("INV-001");
        CHECK(!m.deleteInvoice("INV-001") && sameInv(m.findInvoice("INV-001"), before), "IM-13 delete with outstanding balance rejected, invoice unchanged");
        CHECK(pendingOrder(m) == "INV-001," && !m.undoLastCorrection(), "IM-13 still pending, no undo record left");
    }

    {
        InvoiceManager m;
        m.addInvoice(sales("INV-002", 3000, 3000));
        CHECK(m.deleteInvoice("INV-002") && notFound(m, "INV-002"), "IM-14 delete of a Paid invoice accepted, invoice gone");
    }

    {
        InvoiceManager m;
        m.addInvoice(sales("INV-002", 3000, 3000));
        Invoice before = m.findInvoice("INV-002");
        m.deleteInvoice("INV-002");
        CHECK(m.undoLastCorrection() && sameInv(m.findInvoice("INV-002"), before), "IM-15 undo of delete restores every field");
        CHECK(pendingOrder(m) == "", "IM-15 restored Paid invoice stays out of the queue");
    }

    {
        InvoiceManager m;
        m.addInvoice(sales("INV-001", 12000, 5000));
        Invoice e = m.findInvoice("INV-001"); e.totalAmount = 13000;
        m.editInvoice(e);
        CHECK(!m.deleteInvoice("INV-999"), "IM-16 delete of a missing ID rejected");
        CHECK(m.undoLastCorrection() && near(m.findInvoice("INV-001").totalAmount, 12000) && !m.undoLastCorrection(),
              "IM-16 undo stack unchanged: only the earlier edit is on it");
    }

    {
        InvoiceManager m;
        m.addInvoice(sales("INV-001", 1000, 0));
        CHECK(!m.undoLastCorrection() && !m.getLastMessage().empty() && !notFound(m, "INV-001"),
              "IM-28 undo with no history returns false with a message, invoice untouched (add is not undoable)");
    }

    {
        InvoiceManager m;
        m.addInvoice(sales("INV-001", 12000, 5000));
        m.addInvoice(sales("INV-002", 4000, 0));
        Invoice before = m.findInvoice("INV-001");
        Invoice e = before; e.paidAmount = 13000;
        Invoice f = before; f.paidAmount = -1;
        CHECK(!m.editInvoice(e) && !m.editInvoice(f), "IM-36 edit to paid 13000 > total 12000 and to paid -1 rejected");
        CHECK(sameInv(m.findInvoice("INV-001"), before) && pendingOrder(m) == "INV-001,INV-002,", "IM-36 invoice and queue order unchanged");
        CHECK(!m.undoLastCorrection(), "IM-36 no undo record added");
    }

    {
        InvoiceManager m;
        m.addInvoice(sales("INV-001", 12000, 5000));
        Invoice e = m.findInvoice("INV-001"); e.paidAmount = 8000;
        CHECK(m.editInvoice(e) && near(m.findInvoice("INV-001").remainingAmount, 4000), "IM-37 edit paid 5000 -> 8000: remaining 4000");
        CHECK(receiptEmpty(m), "IM-37 lastReceipt unchanged (a correction is not a payment)");
        CHECK(m.undoLastCorrection() && !m.undoLastCorrection(), "IM-37 exactly one undo record");
    }

    {
        InvoiceManager m;
        m.addInvoice(sales("INV-001", 12000, 12000));
        m.addInvoice(sales("INV-002", 4000, 0));
        Invoice e = m.findInvoice("INV-001"); e.paidAmount = 10000;
        CHECK(m.editInvoice(e) && near(m.findInvoice("INV-001").remainingAmount, 2000), "IM-38 Paid invoice edited to unpaid (remaining 2000)");
        CHECK(pendingOrder(m) == "INV-002,INV-001,", "IM-38 it enters the queue at the REAR");
        CHECK(m.undoLastCorrection() && near(m.findInvoice("INV-001").remainingAmount, 0), "IM-38 undo makes it Paid again");
        CHECK(pendingOrder(m) == "INV-002,", "IM-38 undo removes it from the queue");
    }

    {
        InvoiceManager m;
        m.addSupplier(sup("SUP-01"));
        m.addInvoice(sales("INV-001", 1000, 0));
        CHECK(!m.addInvoice(inv("INV-001", TYPE_PURCHASE, "SUP-01", 2000, 0)) && m.findInvoice("INV-001").type == TYPE_SALES,
              "IM-42 PURCHASE with an ID already used by a SALES invoice rejected");
        CHECK(m.addInvoice(inv("INV-002", TYPE_PURCHASE, "SUP-01", 2000, 0)) && m.findInvoice("INV-002").type == TYPE_PURCHASE,
              "IM-42 PURCHASE with a new ID and a registered supplier accepted");
    }

    {
        InvoiceManager m;
        m.addInvoice(sales("INV-001", 100.004, 0));
        m.addInvoice(sales("INV-002", 100.00, 99.996));
        m.addInvoice(sales("INV-003", 100.00, 99.99));
        Invoice a = m.findInvoice("INV-001");
        CHECK(near(a.totalAmount, 100.00) && near(a.remainingAmount, 100.00), "IM-43 total 100.004 rounded to 100.00");
        CHECK(std::fabs(m.findInvoice("INV-002").remainingAmount) < MONEY_EPS, "IM-43 paid 99.996 on 100.00: remaining counts as 0 (Paid)");
        CHECK(near(m.findInvoice("INV-003").remainingAmount, 0.01), "IM-43 paid 99.99 on 100.00: remaining 0.01 is NOT zero");
        CHECK(pendingOrder(m) == "INV-001,INV-003,", "IM-43 INV-002 (Paid) not queued, INV-003 (0.01) queued");
    }

    {
        InvoiceManager m;
        m.addInvoice(sales("INV-001", 1000, 0));
        m.addInvoice(sales("INV-002", 2000, 0));
        m.addInvoice(sales("INV-003", 3000, 0));
        m.addInvoice(sales("INV-004", 4000, 0));
        CHECK(pendingOrder(m) == "INV-001,INV-002,INV-003,INV-004,", "IM-49 case 1: unpaid and absent -> enqueued at the rear");
        Invoice e = m.findInvoice("INV-002"); e.date = "2026-11-21";
        CHECK(m.editInvoice(e) && pendingOrder(m) == "INV-001,INV-002,INV-003,INV-004,", "IM-49 case 2: unpaid and present -> same position");
        e = m.findInvoice("INV-002"); e.paidAmount = 2000;
        CHECK(m.editInvoice(e) && pendingOrder(m) == "INV-001,INV-003,INV-004,", "IM-49 case 3: paid and present -> removed, others keep order");
        m.addInvoice(sales("INV-005", 500, 500));
        e = m.findInvoice("INV-005"); e.date = "2026-11-22";
        CHECK(m.editInvoice(e) && pendingOrder(m) == "INV-001,INV-003,INV-004,", "IM-49 case 4: paid and absent -> queue unchanged");
    }

    {
        InvoiceManager m;
        m.addInvoice(sales("INV-001", 1000, 0));
        Invoice e = m.findInvoice("INV-001");
        e.totalAmount = 2000; m.editInvoice(e);
        e.totalAmount = 3000; m.editInvoice(e);
        e.totalAmount = 4000; m.editInvoice(e);
        CHECK(near(m.findInvoice("INV-001").totalAmount, 4000), "IM-50 three edits applied (total 4000)");
        bool lifo = m.undoLastCorrection() && near(m.findInvoice("INV-001").totalAmount, 3000);
        lifo = lifo && m.undoLastCorrection() && near(m.findInvoice("INV-001").totalAmount, 2000);
        lifo = lifo && m.undoLastCorrection() && near(m.findInvoice("INV-001").totalAmount, 1000);
        CHECK(lifo, "IM-50 three undos restore 3000, 2000, 1000 (newest first)");
        CHECK(!m.undoLastCorrection() && near(m.findInvoice("INV-001").totalAmount, 1000), "IM-50 fourth undo: nothing to undo");
    }

    {
        InvoiceManager m;
        m.addInvoice(sales("INV-001", 1000, 0));
        m.addInvoice(sales("INV-002", 2000, 0));
        m.addInvoice(sales("INV-003", 3000, 0));
        Invoice before = m.findInvoice("INV-001");
        Invoice e = before; e.totalAmount = 1500;
        m.editInvoice(e);
        CHECK(pendingOrder(m) == "INV-001,INV-002,INV-003,", "IM-51 edit keeps INV-001 at the front");
        CHECK(m.undoLastCorrection() && sameInv(m.findInvoice("INV-001"), before), "IM-51 undo restores every field");
        CHECK(pendingOrder(m) == "INV-002,INV-003,INV-001,", "IM-51 undone unpaid invoice goes to the REAR");
    }

    {
        InvoiceManager m;
        m.addInvoice(sales("INV-001", 1000, 1000));
        m.deleteInvoice("INV-001");
        m.addInvoice(sales("INV-001", 500, 0));
        CHECK(!m.undoLastCorrection() && near(m.findInvoice("INV-001").totalAmount, 500),
              "IM-56 undo of a delete is refused while a new invoice uses the same ID");
        CHECK(m.getLastMessage().find("newer invoice") != std::string::npos, "IM-56 message explains the refusal");
    }

    return testSummary();
}
