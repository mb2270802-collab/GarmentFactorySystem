#include "test_utils.h"
#include "../include/bst.h"

static Invoice makeInv(const std::string& id, double total, double paid) {
    Invoice x;
    x.invoiceID = id; x.type = TYPE_SALES; x.partyID = "CUST-01";
    x.totalAmount = total; x.paidAmount = paid; x.remainingAmount = total - paid;
    x.date = "2026-11-20";
    return x;
}

static Invoice numbered(int n) {
    return makeInv(idOf(n), n * 100.0, n * 10.0);
}

static void insertAll(InvoiceBST& t, const int nums[], int count) {
    for (int i = 0; i < count; ++i) t.insert(numbered(nums[i]));
}

static std::string capture(const InvoiceBST& t, int which) {
    std::ostringstream buf;
    std::streambuf* old = std::cout.rdbuf(buf.rdbuf());
    if (which == 0) t.inorder(); else if (which == 1) t.preorder(); else t.postorder();
    std::cout.rdbuf(old);
    return buf.str();
}

static std::string arrayIds(const InvoiceBST& t) {
    const int n = t.size();
    if (n <= 0) return "";
    Invoice* arr = new Invoice[n];
    int got = t.toArray(arr, n);
    std::string r;
    for (int i = 0; i < got; ++i) r += arr[i].invoiceID + ",";
    delete[] arr;
    return r;
}

int main() {
    std::cout << "=== bst_tests ===\n";
    const Invoice SENTINEL = makeInv("UNCHANGED", 1, 0);
    const int base[] = {50, 30, 70, 20, 40, 80};

    {
        InvoiceBST t;
        Invoice out = SENTINEL;
        std::string in = capture(t, 0), pre = capture(t, 1), post = capture(t, 2);
        CHECK(t.size() == 0 && !t.search("INV-001", out) && sameInv(out, SENTINEL), "BS-01 empty tree: size 0, search false, out unchanged");
        CHECK(in == "No invoices.\n" && pre == in && post == in, "BS-01 empty tree: all three traversals print 'No invoices.'");
        CHECK(t.toArray(&out, 1) == 0 && sameInv(out, SENTINEL), "BS-01 toArray on empty tree returns 0, writes nothing");
    }

    {
        InvoiceBST t;
        insertAll(t, base, 6);
        Invoice out = SENTINEL;
        CHECK(t.size() == 6 && t.search("INV-040", out) && sameInv(out, numbered(40)), "BS-02 search finds a stored invoice with every field");
        out = SENTINEL;
        CHECK(!t.search("INV-045", out) && sameInv(out, SENTINEL), "BS-02 search missing ID: false, out unchanged");
    }

    {
        InvoiceBST t;
        Invoice a = makeInv("INV-001", 1000, 0), out;
        t.insert(a);
        CHECK(!t.insert(makeInv("INV-001", 5, 5)) && t.size() == 1 && t.search("INV-001", out) && sameInv(out, a),
              "BS-03 duplicate insert rejected, size 1, original kept");
    }

    {
        InvoiceBST t;
        Invoice out;
        t.insert(makeInv("INV-001", 1000, 0));
        CHECK(t.remove("INV-001") && t.size() == 0 && !t.search("INV-001", out), "BS-04 remove the only node: tree empty");
        CHECK(t.insert(makeInv("INV-002", 1, 0)) && t.size() == 1, "BS-04 tree usable again after becoming empty");
    }

    {
        InvoiceBST t; insertAll(t, base, 6);
        CHECK(t.remove("INV-020") && t.size() == 5, "BS-05 remove leaf, size 5");
        CHECK(arrayIds(t) == "INV-030,INV-040,INV-050,INV-070,INV-080,", "BS-05 leaf gone, inorder still sorted");
    }

    {
        InvoiceBST t; insertAll(t, base, 6);
        CHECK(t.remove("INV-070") && t.size() == 5, "BS-06 remove node with one child, size 5");
        CHECK(arrayIds(t) == "INV-020,INV-030,INV-040,INV-050,INV-080,", "BS-06 its child INV-080 is still linked, inorder sorted");
    }

    {
        InvoiceBST t; insertAll(t, base, 6);
        CHECK(t.remove("INV-030") && arrayIds(t) == "INV-020,INV-040,INV-050,INV-070,INV-080,",
              "BS-07 remove node with two children, inorder sorted");
        CHECK(idsFrom(capture(t, 1)) == "INV-050,INV-040,INV-020,INV-070,INV-080,",
              "BS-07 replaced by its inorder successor INV-040");
    }

    {
        InvoiceBST t;
        const int nums[] = {50, 30, 70, 20, 80};
        insertAll(t, nums, 5);
        CHECK(t.remove("INV-050") && t.size() == 4, "BS-08 remove the root, size 4");
        CHECK(arrayIds(t) == "INV-020,INV-030,INV-070,INV-080," && idsFrom(capture(t, 1)) == "INV-070,INV-030,INV-020,INV-080,",
              "BS-08 successor INV-070 becomes the root, inorder sorted");
    }

    {
        InvoiceBST t;
        const int nums[] = {50, 30, 70, 60, 80, 65};
        insertAll(t, nums, 6);
        Invoice out;
        CHECK(t.remove("INV-050") && t.size() == 5, "BS-09 remove node whose successor is deep in the right subtree");
        CHECK(idsFrom(capture(t, 1)) == "INV-060,INV-030,INV-070,INV-065,INV-080,",
              "BS-09 INV-060 moves up, its right child INV-065 is re-linked");
        CHECK(t.search("INV-060", out) && sameInv(out, numbered(60)) && arrayIds(t) == "INV-030,INV-060,INV-065,INV-070,INV-080,",
              "BS-09 moved invoice keeps its data, inorder sorted");
    }

    {
        InvoiceBST t; insertAll(t, base, 6);
        CHECK(!t.remove("INV-999") && !t.remove("INV-045") && !t.remove("") && t.size() == 6, "BS-10 remove missing IDs: false, size 6");
        CHECK(idsFrom(capture(t, 1)) == "INV-050,INV-030,INV-020,INV-040,INV-070,INV-080,", "BS-10 tree shape unchanged");
    }

    {
        InvoiceBST t; insertAll(t, base, 6);
        CHECK(idsFrom(capture(t, 0)) == "INV-020,INV-030,INV-040,INV-050,INV-070,INV-080,", "BS-11 inorder (Left, Root, Right)");
        CHECK(idsFrom(capture(t, 1)) == "INV-050,INV-030,INV-020,INV-040,INV-070,INV-080,", "BS-11 preorder (Root, Left, Right)");
        CHECK(idsFrom(capture(t, 2)) == "INV-020,INV-040,INV-030,INV-080,INV-070,INV-050,", "BS-11 postorder (Left, Right, Root)");
    }

    {
        InvoiceBST t;
        const int nums[] = {3, 1, 2};
        insertAll(t, nums, 3);
        Invoice arr[3];
        CHECK(t.toArray(arr, 3) == 3 && arr[0].invoiceID == "INV-001" && arr[1].invoiceID == "INV-002" && arr[2].invoiceID == "INV-003",
              "BS-12 toArray copies all 3 invoices in ID order");
        CHECK(sameInv(arr[1], numbered(2)), "BS-12 copied records keep every field");
    }

    {
        InvoiceBST t;
        const int nums[] = {3, 1, 2, 5, 4};
        insertAll(t, nums, 5);
        Invoice arr[4];
        arr[2] = SENTINEL; arr[3] = SENTINEL;
        CHECK(t.toArray(arr, 2) == 2 && arr[0].invoiceID == "INV-001" && arr[1].invoiceID == "INV-002",
              "BS-13 capacity 2: copies the 2 smallest IDs");
        CHECK(sameInv(arr[2], SENTINEL) && sameInv(arr[3], SENTINEL), "BS-13 nothing written past capacity");
        CHECK(t.toArray(arr, 0) == 0 && t.toArray(arr, -5) == 0 && sameInv(arr[2], SENTINEL),
              "BS-13 capacity 0 or negative returns 0");
    }

    {
        InvoiceBST t;
        bool ok = true;
        Invoice out;
        for (int i = 1; i <= 10; ++i) if (!t.insert(makeInv(idOf(i), i, 0)) || t.size() != i) ok = false;
        for (int i = 1; i <= 10; ++i) if (!t.search(idOf(i), out) || out.invoiceID != idOf(i)) ok = false;
        CHECK(ok, "BS-14 10 sequential IDs: every insert and search works");
        CHECK(idsFrom(capture(t, 1)) == idsFrom(capture(t, 0)), "BS-14 sorted input makes a chain (preorder equals inorder)");
    }

    return testSummary();
}
