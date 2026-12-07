#include "test_utils.h"
#include "../include/invoice_manager.h"
#include <cmath>
#include <sstream>

static Invoice inv(const std::string& id, const std::string& type, const std::string& party,
                   double total, double paid, const std::string& date = "2026-11-20") {
    Invoice x;
    x.invoiceID = id; x.type = type; x.partyID = party;
    x.totalAmount = total; x.paidAmount = paid; x.remainingAmount = total - paid;
    x.date = date;
    return x;
}

static Invoice sales(const std::string& id, double total, double paid) { return inv(id, TYPE_SALES, "CUST-01", total, paid); }

static Supplier sup(const std::string& id) { Supplier s; s.supplierID = id; s.name = "Cairo Cotton Co."; s.phone = "01001234567"; return s; }

static bool near(double a, double b) { return std::fabs(a - b) < 1e-6; }

static bool sameInv(const Invoice& a, const Invoice& b) {
    return a.invoiceID == b.invoiceID && a.type == b.type && a.partyID == b.partyID &&
           near(a.totalAmount, b.totalAmount) && near(a.paidAmount, b.paidAmount) &&
           near(a.remainingAmount, b.remainingAmount) && a.date == b.date;
}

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
    if (p == std::string::npos) return "";
    std::string result;
    for (p = text.find("INV-", p); p != std::string::npos; p = text.find("INV-", p + 4))
        if (p + 7 <= text.size()) result += text.substr(p, 7) + ",";
    return result;
}

static bool receiptEmpty(const InvoiceManager& m) {
    const PaymentReceipt& r = m.getLastReceipt();
    return r.invoiceID.empty() && near(r.amountReceived, 0) && near(r.amountApplied, 0) && near(r.changeReturned, 0);
}

int main() {
    std::cout << "=== integration_tests (InvoiceManager Part A) ===\n";

    {
        InvoiceManager m;
        CHECK(!m.addInvoice(sales("INV-001", -100, 0)), "IM-01 negative total rejected");
        CHECK(notFound(m, "INV-001"), "IM-01 nothing stored");
        CHECK(!m.getLastMessage().empty(), "IM-01 message explains the rejection");
        CHECK(!m.addInvoice(sales("INV-002", 1000000000.01, 0)) && m.addInvoice(sales("INV-003", 1000000000, 0)),
              "IM-01 total above 1000000000.00 rejected, exactly 1000000000.00 accepted");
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
        CHECK(!m.addInvoice(sales("INV-001", 9999, 9999)), "IM-04 second add with the same ID rejected");
        Invoice stored = first; stored.remainingAmount = 1000;
        CHECK(sameInv(m.findInvoice("INV-001"), stored), "IM-04 the first invoice is kept unchanged");
    }

    {
        InvoiceManager m;
        const char* bad[] = {"INV-1", "INV-0001", "ABC-001", "INV-01A", ""};
        bool allRejected = true;
        for (int i = 0; i < 5; ++i) if (m.addInvoice(sales(bad[i], 1000, 0))) allRejected = false;
        CHECK(allRejected, "IM-05 all malformed IDs rejected (format INV- + 3 digits)");
        CHECK(notFound(m, "INV-1") && notFound(m, "INV-0001") && notFound(m, "ABC-001"), "IM-05 none stored");
        CHECK(m.addInvoice(sales("INV-999", 1, 0)), "IM-05 boundary ID INV-999 accepted");
    }

    {
        InvoiceManager m;
        CHECK(!m.addInvoice(inv("INV-001", TYPE_PURCHASE, "SUP-99", 1000, 0)), "IM-06 PURCHASE with unknown supplier rejected");
        CHECK(notFound(m, "INV-001"), "IM-06 nothing stored");
    }

    {
        InvoiceManager m;
        const char* invalidDates[] = {
            "2026-02-29", "2026-02-31", "2026-04-31",
            "2026-13-01", "2026-01-00", "0000-01-01", "1900-02-29"
        };
        const char* invalidIDs[] = {
            "INV-005", "INV-006", "INV-007", "INV-008",
            "INV-009", "INV-010", "INV-011"
        };
        const char* validDates[] = {
            "2024-02-29", "2000-02-29", "2026-04-30",
            "2026-12-31", "2026-02-28"
        };
        bool invalidRejected = true, validAccepted = true;
        CHECK(!m.addInvoice(inv("INV-001", TYPE_SALES, "CUST-01", 1000, 0, "2026/11/20")) &&
              !m.addInvoice(inv("INV-002", TYPE_SALES, "CUST-01", 1000, 0, "")) &&
              !m.addInvoice(inv("INV-003", "RETURN", "CUST-01", 1000, 0)) &&
              !m.addInvoice(inv("INV-004", TYPE_SALES, "", 1000, 0)),
              "IM-07 malformed date, empty date, type and party are rejected");
        for (int i = 0; i < 7; ++i) {
            if (m.addInvoice(inv(invalidIDs[i], TYPE_SALES, "CUST-01", 1000, 0, invalidDates[i]))) invalidRejected = false;
        }
        CHECK(invalidRejected && m.getLastMessage().find("valid Gregorian date") != std::string::npos,
              "IM-07 invalid calendar dates are rejected");
        for (int i = 0; i < 5; ++i) {
            std::string id = "INV-0" + std::to_string(i + 12);
            if (!m.addInvoice(inv(id, TYPE_SALES, "CUST-01", 1000, 0, validDates[i]))) validAccepted = false;
        }
        CHECK(validAccepted, "IM-07 leap-year and valid month-end dates are accepted");
        CHECK(m.findInvoice("INV-012").date == "2024-02-29" &&
              m.findInvoice("INV-013").date == "2000-02-29" &&
              m.findInvoice("INV-015").date == "2026-12-31" &&
              m.findInvoice("INV-016").date == "2026-02-28",
              "IM-07 accepted dates are stored correctly");
        CHECK(notFound(m, "INV-001") && notFound(m, "INV-002") &&
              notFound(m, "INV-003") && notFound(m, "INV-004") &&
              notFound(m, "INV-005") && notFound(m, "INV-011"),
              "IM-07 rejected invoices are not stored");
    }

    {
        InvoiceManager m;
        Invoice x = sales("INV-001", 12000, 5000);
        x.remainingAmount = 1;
        CHECK(m.addInvoice(x), "IM-08 add accepted");
        Invoice s = m.findInvoice("INV-001");
        CHECK(near(s.remainingAmount, 7000), "IM-08 remaining recomputed as 7000 (input ignored)");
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
        Invoice same = m.findInvoice("INV-001");
        CHECK(!m.editInvoice(same), "IM-10 edit with identical values rejected");
        CHECK(!m.getLastMessage().empty(), "IM-10 message explains 'No changes'");
        CHECK(m.undoLastCorrection() && near(m.findInvoice("INV-001").totalAmount, 12000),
              "IM-10 next undo undoes the REAL edit (the rejected edit pushed nothing)");
        CHECK(!m.undoLastCorrection(), "IM-10 stack empty afterwards (add is not undoable)");
    }

    {
        InvoiceManager m;
        m.addInvoice(sales("INV-001", 12000, 5000));
        Invoice before = m.findInvoice("INV-001");
        Invoice e = before; e.totalAmount = 15000;
        CHECK(m.editInvoice(e), "IM-11 edit accepted");
        CHECK(near(m.findInvoice("INV-001").totalAmount, 15000) && near(m.findInvoice("INV-001").remainingAmount, 10000),
              "IM-11 after edit: total 15000, remaining recomputed 10000");
        CHECK(m.undoLastCorrection(), "IM-11 undo accepted");
        CHECK(sameInv(m.findInvoice("INV-001"), before), "IM-11 after undo: total 12000, remaining 7000 again");
    }

    {
        InvoiceManager m;
        m.addInvoice(sales("INV-001", 7000, 0));
        m.addInvoice(sales("INV-002", 4000, 0));
        m.addInvoice(sales("INV-003", 3000, 0));
        Invoice e = m.findInvoice("INV-002"); e.paidAmount = 4000;
        CHECK(m.editInvoice(e) && near(m.findInvoice("INV-002").remainingAmount, 0), "IM-12 edit to Paid accepted");
        CHECK(pendingOrder(m) == "INV-001,INV-003,", "IM-12 Paid middle invoice left the queue");
        CHECK(m.undoLastCorrection() && near(m.findInvoice("INV-002").remainingAmount, 4000), "IM-12 undo: unpaid again");
        CHECK(pendingOrder(m) == "INV-001,INV-002,INV-003,", "IM-12 undo restores the original queue position");
    }

    {
        InvoiceManager m;
        m.addInvoice(sales("INV-001", 12000, 5000));
        Invoice before = m.findInvoice("INV-001");
        CHECK(!m.deleteInvoice("INV-001"), "IM-13 delete with outstanding balance rejected");
        CHECK(sameInv(m.findInvoice("INV-001"), before), "IM-13 invoice unchanged");
        CHECK(pendingOrder(m) == "INV-001,", "IM-13 still pending [needs Part B]");
        CHECK(!m.undoLastCorrection(), "IM-13 no undo record was left");
    }

    {
        InvoiceManager m;
        m.addInvoice(sales("INV-002", 3000, 3000));
        CHECK(m.deleteInvoice("INV-002"), "IM-14 delete Paid invoice accepted");
        CHECK(notFound(m, "INV-002"), "IM-14 findInvoice returns empty ID");
        CHECK(pendingOrder(m) == "", "IM-14 not in the queue [needs Part B]");
    }

    {
        InvoiceManager m;
        m.addInvoice(sales("INV-002", 3000, 3000));
        Invoice before = m.findInvoice("INV-002");
        m.deleteInvoice("INV-002");
        CHECK(m.undoLastCorrection(), "IM-15 undo of delete accepted");
        CHECK(sameInv(m.findInvoice("INV-002"), before), "IM-15 INV-002 restored with all the same values");
        CHECK(pendingOrder(m) == "", "IM-15 restored Paid invoice stays out of the queue [needs Part B]");

        m.addInvoice(sales("INV-003", 1000, 0));
        m.editInvoice(sales("INV-003", 1500, 0));
        Invoice original = sales("INV-001", 3000, 3000);
        CHECK(m.addInvoice(original) && m.deleteInvoice("INV-001"), "IM-15 second paid invoice added and deleted");
        CHECK(!m.addInvoice(sales("INV-001", 500, 0)) && notFound(m, "INV-001") &&
              m.getLastMessage().find("restored with Undo") != std::string::npos,
              "IM-15 the deleted ID cannot be reused while its deletion can be undone");
        CHECK(m.undoLastCorrection() && sameInv(m.findInvoice("INV-001"), original),
              "IM-15 undo restores the deleted invoice");
        CHECK(m.undoLastCorrection() && near(m.findInvoice("INV-003").totalAmount, 1000) && pendingOrder(m) == "INV-003,",
              "IM-15 the older edit can still be undone after that");
    }

    {
        InvoiceManager m;
        m.addInvoice(sales("INV-001", 12000, 5000));
        Invoice e = m.findInvoice("INV-001"); e.totalAmount = 13000;
        m.editInvoice(e);
        CHECK(!m.deleteInvoice("INV-999"), "IM-16 delete of a missing ID rejected");
        CHECK(m.undoLastCorrection() && near(m.findInvoice("INV-001").totalAmount, 12000), "IM-16 next undo is the earlier edit (stack unchanged)");
        CHECK(!m.undoLastCorrection(), "IM-16 nothing else on the stack");
    }

    {
        InvoiceManager m;
        CHECK(!m.deleteInvoice("INV-001") && !m.getLastMessage().empty(), "IM-17 delete on empty system: false + message");
        CHECK(!m.undoLastCorrection() && !m.getLastMessage().empty(), "IM-17 undo on empty system: false + message");
        CHECK(!m.processPendingInvoice(100, PAYMENT_CASH) && !m.getLastMessage().empty(), "IM-17 process on empty system: false + message");
        CHECK(notFound(m, "INV-001"), "IM-17 find on empty system: empty ID");
    }

    {
        InvoiceManager m;
        m.addInvoice(sales("INV-001", 1000, 0));
        CHECK(!m.undoLastCorrection(), "IM-28 undo returns false ('Nothing to undo')");
        CHECK(!m.getLastMessage().empty(), "IM-28 message set");
        CHECK(!notFound(m, "INV-001"), "IM-28 existing invoice untouched");
    }

    {
        InvoiceManager m;
        m.addInvoice(sales("INV-001", 12000, 5000));
        m.addInvoice(sales("INV-002", 4000, 0));
        Invoice before = m.findInvoice("INV-001");
        Invoice e = before; e.paidAmount = 13000;
        CHECK(!m.editInvoice(e), "IM-36 paid 13000 > total 12000 rejected");
        e.paidAmount = -1;
        CHECK(!m.editInvoice(e), "IM-36 paid -1 rejected");
        CHECK(sameInv(m.findInvoice("INV-001"), before), "IM-36 BST unchanged");
        CHECK(pendingOrder(m) == "INV-001,INV-002,", "IM-36 queue order unchanged [needs Part B]");
        CHECK(!m.undoLastCorrection(), "IM-36 undo stack unchanged (still empty)");
    }

    {
        InvoiceManager m;
        m.addInvoice(sales("INV-001", 12000, 5000));
        Invoice e = m.findInvoice("INV-001"); e.paidAmount = 8000;
        CHECK(m.editInvoice(e) && near(m.findInvoice("INV-001").remainingAmount, 4000), "IM-37 remaining 4000");
        CHECK(receiptEmpty(m), "IM-37 lastReceipt unchanged (a correction is not a payment)");
        CHECK(m.undoLastCorrection() && !m.undoLastCorrection(), "IM-37 exactly one undo record");
    }

    {
        InvoiceManager m;
        m.addInvoice(sales("INV-001", 1000, 0));
        m.addInvoice(sales("INV-002", 4000, 4000));
        m.addInvoice(sales("INV-003", 3000, 0));
        Invoice e = m.findInvoice("INV-002"); e.paidAmount = 2000;
        CHECK(m.editInvoice(e) && near(m.findInvoice("INV-002").remainingAmount, 2000), "IM-38 paid invoice corrected to unpaid");
        CHECK(pendingOrder(m) == "INV-001,INV-003,INV-002,", "IM-38 newly unpaid invoice enters the queue at the rear");
        CHECK(m.undoLastCorrection() && near(m.findInvoice("INV-002").remainingAmount, 0), "IM-38 undo makes it Paid again");
        CHECK(pendingOrder(m) == "INV-001,INV-003,", "IM-38 undo leaves no duplicate or paid queue entry");
    }

    {
        InvoiceManager m;
        CHECK(m.addSupplier(sup("SUP-01")), "IM-42 setup: supplier SUP-01 registered");
        CHECK(m.addInvoice(sales("INV-001", 1000, 0)), "IM-42 SALES INV-001 accepted");
        CHECK(!m.addInvoice(inv("INV-001", TYPE_PURCHASE, "SUP-01", 2000, 0)), "IM-42 PURCHASE with the same ID rejected");
        CHECK(m.findInvoice("INV-001").type == TYPE_SALES, "IM-42 stored invoice is still the SALES one");
        CHECK(m.addInvoice(inv("INV-002", TYPE_PURCHASE, "SUP-01", 2000, 0)), "IM-42 PURCHASE INV-002 accepted");
        CHECK(!m.addInvoice(sales("INV-002", 500, 0)) && m.findInvoice("INV-002").type == TYPE_PURCHASE,
              "IM-42 SALES with a PURCHASE ID rejected, PURCHASE kept");
    }

    {
        InvoiceManager m;
        CHECK(m.addInvoice(sales("INV-001", 100.004, 0)), "IM-43 total 100.004 accepted");
        Invoice a = m.findInvoice("INV-001");
        CHECK(std::fabs(a.totalAmount - 100.00) < 1e-9 && std::fabs(a.remainingAmount - 100.00) < 1e-9,
              "IM-43 total and remaining rounded to 100.00");
        CHECK(m.addInvoice(sales("INV-002", 100.00, 99.996)), "IM-43 paid 99.996 on 100.00 accepted");
        Invoice b = m.findInvoice("INV-002");
        CHECK(std::fabs(b.remainingAmount) < MONEY_EPS, "IM-43 remaining below MONEY_EPS counts as 0 (Paid)");
        CHECK(m.addInvoice(sales("INV-003", 100.00, 99.99)), "IM-43 paid 99.99 on 100.00 accepted");
        Invoice c = m.findInvoice("INV-003");
        CHECK(std::fabs(c.remainingAmount - 0.01) < 1e-9, "IM-43 remaining 0.01 is NOT zero (above MONEY_EPS)");
        CHECK(pendingOrder(m) == "INV-001,INV-003,", "IM-43 INV-002 (Paid) not queued, INV-003 (0.01) queued [needs Part B]");
    }

    {
        InvoiceManager m;
        m.addInvoice(sales("INV-001", 1000, 0));
        m.addInvoice(sales("INV-002", 2000, 0));
        m.addInvoice(sales("INV-003", 3000, 0));
        m.addInvoice(sales("INV-004", 4000, 0));
        CHECK(pendingOrder(m) == "INV-001,INV-002,INV-003,INV-004,", "IM-49 case 1: unpaid and absent -> enqueued at the rear");
        Invoice e = m.findInvoice("INV-002"); e.date = "2026-11-21";
        CHECK(m.editInvoice(e), "IM-49 case 2 setup: date edit of unpaid INV-002 accepted");
        CHECK(pendingOrder(m) == "INV-001,INV-002,INV-003,INV-004,", "IM-49 case 2: unpaid and present -> same position");
        e = m.findInvoice("INV-002"); e.paidAmount = 2000;
        m.editInvoice(e);
        CHECK(pendingOrder(m) == "INV-001,INV-003,INV-004,", "IM-49 case 3: paid and present -> removed, others keep order");
        m.addInvoice(sales("INV-005", 500, 500));
        e = m.findInvoice("INV-005"); e.date = "2026-11-22";
        CHECK(m.editInvoice(e), "IM-49 case 4 setup: date edit of paid INV-005 accepted");
        CHECK(pendingOrder(m) == "INV-001,INV-003,INV-004,", "IM-49 case 4: paid and absent -> queue unchanged");
    }

    {
        InvoiceManager m;
        m.addInvoice(sales("INV-001", 500, 0));
        m.addInvoice(sales("INV-002", 1000, 0));
        m.addInvoice(sales("INV-003", 1500, 0));
        Invoice e = m.findInvoice("INV-002");
        e.totalAmount = 2000; m.editInvoice(e);
        e = m.findInvoice("INV-002"); e.totalAmount = 3000; m.editInvoice(e);
        e = m.findInvoice("INV-002"); e.totalAmount = 4000; m.editInvoice(e);
        CHECK(near(m.findInvoice("INV-002").totalAmount, 4000) && pendingOrder(m) == "INV-001,INV-002,INV-003,",
              "IM-50 three edits applied while middle invoice keeps its position");
        CHECK(m.undoLastCorrection() && near(m.findInvoice("INV-002").totalAmount, 3000) && pendingOrder(m) == "INV-001,INV-002,INV-003,", "IM-50 undo 1 -> 3000, queue restored");
        CHECK(m.undoLastCorrection() && near(m.findInvoice("INV-002").totalAmount, 2000) && pendingOrder(m) == "INV-001,INV-002,INV-003,", "IM-50 undo 2 -> 2000, queue restored");
        CHECK(m.undoLastCorrection() && near(m.findInvoice("INV-002").totalAmount, 1000) && pendingOrder(m) == "INV-001,INV-002,INV-003,", "IM-50 undo 3 -> 1000, queue restored");
        CHECK(!m.undoLastCorrection() && near(m.findInvoice("INV-002").totalAmount, 1000), "IM-50 undo 4 -> nothing to undo");
    }

    {
        InvoiceManager m;
        m.addInvoice(sales("INV-001", 1000, 0));
        m.addInvoice(sales("INV-002", 2000, 0));
        m.addInvoice(sales("INV-003", 3000, 0));
        Invoice before = m.findInvoice("INV-002");
        Invoice e = before; e.totalAmount = 2500;
        m.editInvoice(e);
        CHECK(pendingOrder(m) == "INV-001,INV-002,INV-003,", "IM-51 editing the middle unpaid invoice keeps its position");
        CHECK(m.undoLastCorrection() && sameInv(m.findInvoice("INV-002"), before), "IM-51 undo restores every field");
        CHECK(pendingOrder(m) == "INV-001,INV-002,INV-003,", "IM-51 undo restores the complete original queue order");
    }

    {
        InvoiceManager m;
        m.addInvoice(sales("INV-001", 1000, 0));
        m.addInvoice(sales("INV-002", 2000, 0));
        m.addInvoice(sales("INV-003", 3000, 0));
        Invoice e = m.findInvoice("INV-002"); e.totalAmount = 2500;
        CHECK(m.editInvoice(e), "IM-53 setup: one real edit (2000 -> 2500)");
        Invoice before = m.findInvoice("INV-002");
        e = before; e.date = "2025-02-29";
        CHECK(!m.editInvoice(e), "IM-53 edit to non-leap February 29 rejected");
        CHECK(m.getLastMessage().find("valid Gregorian date") != std::string::npos, "IM-53 message mentions a valid Gregorian date");
        CHECK(m.findInvoice("INV-002").date == "2026-11-20" && sameInv(m.findInvoice("INV-002"), before), "IM-53 original date and every other field unchanged");
        CHECK(pendingOrder(m) == "INV-001,INV-002,INV-003,", "IM-53 queue order and contents unchanged [needs Part B]");
        CHECK(m.undoLastCorrection() && near(m.findInvoice("INV-002").totalAmount, 2000),
              "IM-53 next undo undoes the REAL edit (the rejected edit pushed nothing)");
        CHECK(!m.undoLastCorrection(), "IM-53 undo stack unchanged (stack empty after the one real undo)");
    }


    return testSummary();
}
