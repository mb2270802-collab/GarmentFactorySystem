#include "test_utils.h"
#include "../include/queue.h"
#include <iostream>
#include <string>
using namespace std;


int main() {
    cout << "=== queue_tests ===\n";

    {
        Queue q;
        string out = "UNCHANGED";
        CHECK(!q.dequeue(out), "QU-01 dequeue on empty queue returns false");
        CHECK(out == "UNCHANGED", "QU-01 out is unchanged");
        CHECK(q.isEmpty() && q.size() == 0, "QU-01 queue is still empty");
    }

    {
        Queue q;
        string out = "UNCHANGED";
        CHECK(!q.front(out), "QU-02 front on empty queue returns false");
        CHECK(out == "UNCHANGED", "QU-02 out is unchanged");
    }

    {
        Queue q;
        string out;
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

    {
        Queue q;
        string a, b, c;
        q.enqueue("INV-001"); q.enqueue("INV-002"); q.enqueue("INV-003");
        CHECK(q.size() == 3, "QU-04 size 3");
        bool ok = q.dequeue(a) && q.dequeue(b) && q.dequeue(c);
        CHECK(ok && a == "INV-001" && b == "INV-002" && c == "INV-003", "QU-04 dequeues A, B, C in FIFO order");
        CHECK(q.isEmpty() && q.size() == 0, "QU-04 empty at the end");
    }

    {
        Queue q;
        string out;
        q.enqueue("INV-001");
        q.dequeue(out);
        q.enqueue("INV-002");
        CHECK(q.size() == 1, "QU-05 size 1 after refill");
        CHECK(q.front(out) && out == "INV-002", "QU-05 front is B (tail was reset when the queue became empty)");
        q.enqueue("INV-003");
        string x, y;
        CHECK(q.dequeue(x) && q.dequeue(y) && x == "INV-002" && y == "INV-003", "QU-05 B then C: links are correct after refill");
    }




    return testSummary();
}
