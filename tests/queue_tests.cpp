// queue_tests.cpp  -  OWNER: Mohamed Adel (Queue)
// Case IDs match tests/TEST_CASES.md (record the actual result there).
// Compile command: see tests/README.md
#include "test_utils.h"
#include "../include/queue.h"
#include <sstream>

// "INV-007" for i = 7 (i must be 1..999).
static std::string idOf(int i) {
    std::ostringstream os;
    os << "INV-" << (i < 100 ? "0" : "") << (i < 10 ? "0" : "") << i;
    return os.str();
}

int main() {
    std::cout << "=== queue_tests ===\n";

    // QU-01 [Empty] dequeue() on a new queue -> false, out unchanged, no crash
    {
        Queue q;
        std::string out = "UNCHANGED";
        CHECK(!q.dequeue(out), "QU-01 dequeue on empty queue returns false");
        CHECK(out == "UNCHANGED", "QU-01 out is unchanged");
        CHECK(q.isEmpty() && q.size() == 0, "QU-01 queue is still empty");
    }

    // QU-02 [Empty] front() on a new queue -> false, out unchanged, no crash
    {
        Queue q;
        std::string out = "UNCHANGED";
        CHECK(!q.front(out), "QU-02 front on empty queue returns false");
        CHECK(out == "UNCHANGED", "QU-02 out is unchanged");
    }

    // QU-03 [Single] enqueue A; front; dequeue
    {
        Queue q;
        std::string out;
        q.enqueue("INV-001");
        CHECK(!q.isEmpty() && q.size() == 1, "QU-03 size 1 after one enqueue");
        CHECK(q.front(out) && out == "INV-001", "QU-03 front gives A");
        CHECK(q.size() == 1, "QU-03 front does not remove (size still 1)");
        out = "";
        CHECK(q.dequeue(out) && out == "INV-001", "QU-03 dequeue gives A");
        CHECK(q.isEmpty() && q.size() == 0, "QU-03 empty after dequeue");
        out = "UNCHANGED";
        CHECK(!q.front(out) && out == "UNCHANGED", "QU-03 front fails again after it became empty");
    }

    // QU-04 [Normal] enqueue A, B, C; dequeue x3 -> A, B, C (FIFO)
    {
        Queue q;
        std::string a, b, c;
        q.enqueue("INV-001"); q.enqueue("INV-002"); q.enqueue("INV-003");
        CHECK(q.size() == 3, "QU-04 size 3");
        bool ok = q.dequeue(a) && q.dequeue(b) && q.dequeue(c);
        CHECK(ok && a == "INV-001" && b == "INV-002" && c == "INV-003", "QU-04 dequeues A, B, C in FIFO order");
        CHECK(q.isEmpty() && q.size() == 0, "QU-04 empty at the end");
    }

    // QU-05 [Boundary] enqueue A; dequeue; enqueue B; front -> B (head/tail reset)
    {
        Queue q;
        std::string out;
        q.enqueue("INV-001");
        q.dequeue(out);
        q.enqueue("INV-002");
        CHECK(q.size() == 1, "QU-05 size 1 after refill");
        CHECK(q.front(out) && out == "INV-002", "QU-05 front is B (tail was reset when the queue became empty)");
        q.enqueue("INV-003");
        std::string x, y;
        CHECK(q.dequeue(x) && q.dequeue(y) && x == "INV-002" && y == "INV-003", "QU-05 B then C: links are correct after refill");
    }

    // QU-06 [Normal] enqueue A,B,C; rotate size() times (dequeue + enqueue) -> order still A, B, C
    {
        Queue q;
        q.enqueue("INV-001"); q.enqueue("INV-002"); q.enqueue("INV-003");
        int n = q.size();
        std::string id;
        for (int i = 0; i < n; ++i) { q.dequeue(id); q.enqueue(id); }
        CHECK(q.size() == 3, "QU-06 size still 3 after a full rotation");
        std::string a, b, c;
        bool ok = q.dequeue(a) && q.dequeue(b) && q.dequeue(c);
        CHECK(ok && a == "INV-001" && b == "INV-002" && c == "INV-003", "QU-06 order still A, B, C");
    }

    // QU-07 [Boundary] empty-and-refill cycles: head and tail reset every time the last element leaves
    {
        Queue q;
        bool ok = true;
        std::string out;
        for (int cycle = 0; cycle < 3; ++cycle) {
            std::string a = idOf(cycle * 2 + 1), b = idOf(cycle * 2 + 2), x, y;
            q.enqueue(a); q.enqueue(b);
            if (q.size() != 2) ok = false;
            if (!q.dequeue(x) || !q.dequeue(y) || x != a || y != b) ok = false;
            out = "UNCHANGED";
            if (!q.isEmpty() || q.size() != 0 || q.front(out) || out != "UNCHANGED") ok = false;
        }
        CHECK(ok, "QU-07 three empty/refill cycles: FIFO each time, empty state correct each time");
        q.enqueue("INV-100");   // leave one element: the destructor must free it (check with -fsanitize=address)
        CHECK(q.size() == 1, "QU-07 size 1 before the destructor runs");
    }

    // QU-08 [Boundary/stress] many enqueue/dequeue operations: FIFO order kept
    {
        Queue q;
        for (int i = 1; i <= 999; ++i) q.enqueue(idOf(i));
        CHECK(q.size() == 999, "QU-08 size 999 after 999 enqueues");
        bool ok = true;
        std::string out;
        for (int i = 1; i <= 500; ++i) if (!q.dequeue(out) || out != idOf(i)) ok = false;
        CHECK(ok && q.size() == 499, "QU-08 first 500 dequeues in FIFO order, size 499");
        for (int i = 1; i <= 300; ++i) q.enqueue(idOf(i));   // interleave: add 300 more at the rear
        CHECK(q.size() == 799, "QU-08 size 799 after 300 more enqueues");
        for (int i = 501; i <= 999; ++i) if (!q.dequeue(out) || out != idOf(i)) ok = false;
        for (int i = 1; i <= 300; ++i) if (!q.dequeue(out) || out != idOf(i)) ok = false;
        CHECK(ok, "QU-08 remaining 799 dequeued in exact FIFO order, none lost");
        CHECK(q.isEmpty() && q.size() == 0 && !q.dequeue(out), "QU-08 empty at the end; extra dequeue fails");
    }

    return testSummary();
}
