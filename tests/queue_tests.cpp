#include "test_utils.h"
#include "../include/queue.h"

using namespace std;

int main() {
    cout << "=== queue_tests ===\n";

    {
        Queue q;
        string out = "UNCHANGED";
        CHECK(!q.dequeue(out) && out == "UNCHANGED", "QU-01 dequeue on empty queue returns false, out unchanged");
        CHECK(q.isEmpty() && q.size() == 0, "QU-01 queue is still empty");
    }

    {
        Queue q;
        string out = "UNCHANGED";
        CHECK(!q.front(out) && out == "UNCHANGED", "QU-02 front on empty queue returns false, out unchanged");
    }

    {
        Queue q;
        string out;
        q.enqueue("INV-001");
        CHECK(!q.isEmpty() && q.size() == 1, "QU-03 size 1 after one enqueue");
        CHECK(q.front(out) && out == "INV-001" && q.size() == 1, "QU-03 front gives A and does not remove it");
        out = "";
        CHECK(q.dequeue(out) && out == "INV-001" && q.isEmpty() && q.size() == 0, "QU-03 dequeue gives A, queue empty");
    }

    {
        Queue q;
        string a, b, c;
        q.enqueue("INV-001"); q.enqueue("INV-002"); q.enqueue("INV-003");
        CHECK(q.size() == 3, "QU-04 size 3");
        bool ok = q.dequeue(a) && q.dequeue(b) && q.dequeue(c);
        CHECK(ok && a == "INV-001" && b == "INV-002" && c == "INV-003" && q.isEmpty(), "QU-04 dequeues A, B, C in FIFO order, then empty");
    }

    {
        Queue q;
        string out;
        q.enqueue("INV-001");
        q.dequeue(out);
        q.enqueue("INV-002");
        CHECK(q.size() == 1 && q.front(out) && out == "INV-002", "QU-05 refill after empty: front is B (tail was reset)");
        q.enqueue("INV-003");
        string x, y;
        CHECK(q.dequeue(x) && q.dequeue(y) && x == "INV-002" && y == "INV-003", "QU-05 B then C: links are correct after refill");
    }

    {
        Queue q;
        q.enqueue("INV-001"); q.enqueue("INV-002"); q.enqueue("INV-003");
        string id;
        for (int i = 0; i < 3; ++i) {
            q.dequeue(id);
            q.enqueue(id);
        }
        string a, b, c;
        bool ok = q.size() == 3 && q.dequeue(a) && q.dequeue(b) && q.dequeue(c);
        CHECK(ok && a == "INV-001" && b == "INV-002" && c == "INV-003", "QU-06 full rotation keeps size 3 and order A, B, C");
    }

    {
        Queue q;
        for (int i = 1; i <= 999; ++i) q.enqueue(idOf(i));
        CHECK(q.size() == 999, "QU-07 size 999 after 999 enqueues");
        bool ok = true;
        string out;
        for (int i = 1; i <= 500; ++i) if (!q.dequeue(out) || out != idOf(i)) ok = false;
        CHECK(ok && q.size() == 499, "QU-07 first 500 dequeues in FIFO order, size 499");
        for (int i = 1; i <= 300; ++i) q.enqueue(idOf(i));
        CHECK(q.size() == 799, "QU-07 size 799 after 300 more enqueues");
        for (int i = 501; i <= 999; ++i) if (!q.dequeue(out) || out != idOf(i)) ok = false;
        for (int i = 1; i <= 300; ++i) if (!q.dequeue(out) || out != idOf(i)) ok = false;
        CHECK(ok && q.isEmpty() && !q.dequeue(out), "QU-07 remaining 799 dequeued in FIFO order, then empty; extra dequeue fails");
    }

    return testSummary();
}
