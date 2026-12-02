// stack_tests.cpp  -  OWNER: Wadaa Mahmoud (Stack)
// Case IDs match tests/TEST_CASES.md (record the actual result there).
// Compile command: see tests/README.md
#include "test_utils.h"
#include "../include/stack.h"
#include <cmath>
#include <sstream>

// Builds an invoice with recognisable values.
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

// True if every field of a and b is the same.
static bool sameInv(const Invoice& a, const Invoice& b) {
    return a.invoiceID == b.invoiceID && a.type == b.type && a.partyID == b.partyID &&
           std::fabs(a.totalAmount - b.totalAmount) < 1e-9 &&
           std::fabs(a.paidAmount - b.paidAmount) < 1e-9 &&
           std::fabs(a.remainingAmount - b.remainingAmount) < 1e-9 && a.date == b.date;
}

// "INV-007" for i = 7 (i must be 1..999).
static std::string idOf(int i) {
    std::ostringstream os;
    os << "INV-" << (i < 100 ? "0" : "") << (i < 10 ? "0" : "") << i;
    return os.str();
}

int main() {
    std::cout << "=== stack_tests ===\n";
    const Invoice SENTINEL = makeInv("UNCHANGED", 1, 0);

    // ST-01 [Empty] pop() on a new stack -> false, out unchanged, no crash
    {
        Stack s;
        Invoice out = SENTINEL;
        CHECK(!s.pop(out), "ST-01 pop on empty stack returns false");
        CHECK(sameInv(out, SENTINEL), "ST-01 out is unchanged");
        CHECK(s.isEmpty() && s.size() == 0, "ST-01 stack is still empty");
    }

    // ST-02 [Empty] peek() on a new stack -> false, out unchanged, no crash
    {
        Stack s;
        Invoice out = SENTINEL;
        CHECK(!s.peek(out), "ST-02 peek on empty stack returns false");
        CHECK(sameInv(out, SENTINEL), "ST-02 out is unchanged");
        CHECK(s.isEmpty() && s.size() == 0, "ST-02 stack is still empty");
    }

    // ST-03 [Single] push A; peek; pop
    {
        Stack s;
        Invoice a = makeInv("INV-001", 1000, 200);
        Invoice out;
        s.push(a);
        CHECK(!s.isEmpty() && s.size() == 1, "ST-03 size 1 after one push");
        CHECK(s.peek(out) && sameInv(out, a), "ST-03 peek returns A");
        CHECK(s.size() == 1, "ST-03 peek does not remove (size still 1)");
        out = SENTINEL;
        CHECK(s.pop(out) && sameInv(out, a), "ST-03 pop returns A");
        CHECK(s.isEmpty() && s.size() == 0, "ST-03 empty after pop");
        out = SENTINEL;
        CHECK(!s.pop(out) && sameInv(out, SENTINEL), "ST-03 second pop fails, out unchanged");
    }

    // ST-04 [Normal] push A, B, C; pop x3 -> C, B, A; size 3,2,1,0
    {
        Stack s;
        Invoice a = makeInv("INV-001", 100, 0);
        Invoice b = makeInv("INV-002", 200, 0);
        Invoice c = makeInv("INV-003", 300, 0);
        Invoice out;
        s.push(a);
        s.push(b);
        s.push(c);
        CHECK(s.size() == 3, "ST-04 size 3 after three pushes");
        CHECK(s.pop(out) && sameInv(out, c) && s.size() == 2, "ST-04 first pop is C, size 2");
        CHECK(s.pop(out) && sameInv(out, b) && s.size() == 1, "ST-04 second pop is B, size 1");
        CHECK(s.pop(out) && sameInv(out, a) && s.size() == 0, "ST-04 third pop is A, size 0");
        CHECK(s.isEmpty(), "ST-04 empty at the end");
    }

    // ST-05 [Normal] push X; change the original X; pop -> popped copy has the OLD values
    {
        Stack s;
        Invoice x = makeInv("INV-004", 12000, 5000);
        const Invoice original = x;
        s.push(x);
        x.totalAmount = 15000;
        x.paidAmount = 1;
        x.remainingAmount = 14999;
        x.partyID = "CHANGED";
        x.date = "2030-01-01";
        x.type = TYPE_PURCHASE;
        Invoice out;
        CHECK(s.peek(out) && sameInv(out, original),
              "ST-05 peek shows the old values (independent copy)");
        CHECK(s.pop(out) && sameInv(out, original), "ST-05 pop returns all 7 old fields");
    }

    // ST-06 [Boundary] reuse after becoming empty: push A, B; pop both; push C; peek
    {
        Stack s;
        Invoice a = makeInv("INV-001", 100, 0);
        Invoice b = makeInv("INV-002", 200, 0);
        Invoice c = makeInv("INV-003", 300, 0);
        Invoice out;
        s.push(a);
        s.push(b);
        bool p1 = s.pop(out);
        bool p2 = s.pop(out);
        CHECK(p1 && p2 && s.isEmpty() && s.size() == 0, "ST-06 empty after popping both");
        s.push(c);
        CHECK(s.size() == 1 && s.peek(out) && sameInv(out, c),
              "ST-06 stack works again: peek gives C, size 1");
        s.push(a);  // leave 2 items inside: the destructor must free them (check with -fsanitize=address)
        CHECK(s.size() == 2, "ST-06 size 2 before the destructor runs");
    }

    // ST-07 [Boundary/stress] many pushes and pops: LIFO order, no lost elements
    {
        Stack s;
        const int N = 999;
        for (int i = 1; i <= N; ++i) s.push(makeInv(idOf(i), i * 10.0, i * 1.0));
        CHECK(s.size() == N, "ST-07 size 999 after 999 pushes");
        bool lifoOK = true;
        Invoice out;
        for (int i = N; i >= 500; --i) {               // pop 500 items
            if (!s.pop(out) || !sameInv(out, makeInv(idOf(i), i * 10.0, i * 1.0))) lifoOK = false;
        }
        CHECK(lifoOK, "ST-07 first 500 pops come out in exact reverse order with all fields");
        CHECK(s.size() == 499, "ST-07 size 499 after 500 pops");
        for (int i = 500; i <= 700; ++i) {             // push 201 again
            s.push(makeInv(idOf(i), i * 10.0, i * 1.0));
        }
        CHECK(s.size() == 700, "ST-07 size 700 after pushing 201 more");
        for (int i = 700; i >= 1; --i) {
            if (!s.pop(out) || !sameInv(out, makeInv(idOf(i), i * 10.0, i * 1.0))) lifoOK = false;
        }
        CHECK(lifoOK, "ST-07 all remaining items popped in LIFO order, none lost");
        out = SENTINEL;
        CHECK(s.isEmpty() && !s.pop(out) && sameInv(out, SENTINEL),
              "ST-07 empty at the end; extra pop fails");
    }

    return testSummary();
}
