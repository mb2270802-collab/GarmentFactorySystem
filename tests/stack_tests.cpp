#include "test_utils.h"
#include "../include/stack.h"

static Invoice makeInv(const std::string& id, double total, double paid) {
    Invoice x;
    x.invoiceID = id;
    x.type = TYPE_SALES;
    x.partyID = "CUST-01";
    x.totalAmount = total;
    x.paidAmount = paid;
    x.remainingAmount = total - paid;
    x.date = "2026-11-20";
    return x;
}

static Invoice numbered(int i) {
    return makeInv(idOf(i), i * 10.0, i * 1.0);
}

int main() {
    std::cout << "=== stack_tests ===\n";
    const Invoice SENTINEL = makeInv("UNCHANGED", 1, 0);

    {
        Stack s;
        Invoice out = SENTINEL;
        CHECK(!s.pop(out) && sameInv(out, SENTINEL), "ST-01 pop on empty stack returns false, out unchanged");
        CHECK(s.isEmpty() && s.size() == 0, "ST-01 stack is still empty");
    }

    {
        Stack s;
        Invoice out = SENTINEL;
        CHECK(!s.peek(out) && sameInv(out, SENTINEL), "ST-02 peek on empty stack returns false, out unchanged");
    }

    {
        Stack s;
        Invoice a = makeInv("INV-001", 1000, 200), out;
        s.push(a);
        CHECK(!s.isEmpty() && s.size() == 1, "ST-03 size 1 after one push");
        CHECK(s.peek(out) && sameInv(out, a) && s.size() == 1, "ST-03 peek returns A and does not remove it");
        out = SENTINEL;
        CHECK(s.pop(out) && sameInv(out, a) && s.isEmpty() && s.size() == 0, "ST-03 pop returns A, stack empty");
    }

    {
        Stack s;
        Invoice a = makeInv("INV-001", 100, 0), b = makeInv("INV-002", 200, 0), c = makeInv("INV-003", 300, 0), out;
        s.push(a); s.push(b); s.push(c);
        CHECK(s.size() == 3, "ST-04 size 3 after three pushes");
        CHECK(s.pop(out) && sameInv(out, c) && s.size() == 2, "ST-04 first pop is C, size 2");
        CHECK(s.pop(out) && sameInv(out, b) && s.size() == 1, "ST-04 second pop is B, size 1");
        CHECK(s.pop(out) && sameInv(out, a) && s.isEmpty(), "ST-04 third pop is A, stack empty");
    }

    {
        Stack s;
        Invoice x = makeInv("INV-004", 12000, 5000);
        const Invoice original = x;
        s.push(x);
        x.totalAmount = 15000; x.paidAmount = 1; x.remainingAmount = 14999;
        x.partyID = "CHANGED"; x.date = "2030-01-01"; x.type = TYPE_PURCHASE;
        Invoice out;
        CHECK(s.peek(out) && sameInv(out, original), "ST-05 stored snapshot keeps the old values (independent copy)");
    }

    {
        Stack s;
        const int n = 999;
        for (int i = 1; i <= n; ++i) s.push(numbered(i));
        CHECK(s.size() == n, "ST-06 size 999 after 999 pushes");
        bool lifoOK = true;
        Invoice out;
        for (int i = n; i >= 500; --i) if (!s.pop(out) || !sameInv(out, numbered(i))) lifoOK = false;
        CHECK(lifoOK && s.size() == 499, "ST-06 first 500 pops in exact reverse order, size 499");
        for (int i = 500; i <= 700; ++i) s.push(numbered(i));
        CHECK(s.size() == 700, "ST-06 size 700 after pushing 201 more");
        for (int i = 700; i >= 1; --i) if (!s.pop(out) || !sameInv(out, numbered(i))) lifoOK = false;
        out = SENTINEL;
        CHECK(lifoOK && s.isEmpty() && !s.pop(out) && sameInv(out, SENTINEL),
              "ST-06 remaining 700 popped in LIFO order, then empty; extra pop fails");
    }

    return testSummary();
}
