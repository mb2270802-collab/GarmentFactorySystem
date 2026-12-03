// bst_tests.cpp  -  OWNER: Mohra Adel (Binary Search Tree / InvoiceBST)
// Case IDs match tests/TEST_CASES.md (record the actual result there).
// Compile command: see tests/README.md
#include "test_utils.h"
#include "../include/bst.h"
#include <cmath>
#include <sstream>

static Invoice makeInv(const std::string& id, double total, double paid) {
    Invoice x;
    x.invoiceID = id; x.type = TYPE_SALES; x.partyID = "CUST-01";
    x.totalAmount = total; x.paidAmount = paid; x.remainingAmount = total - paid;
    x.date = "2026-11-20";
    return x;
}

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

// Inserts INV-<n> for each number in nums (with values derived from n).
static void insertAll(InvoiceBST& t, const int nums[], int count) {
    for (int i = 0; i < count; ++i) t.insert(makeInv(idOf(nums[i]), nums[i] * 100.0, nums[i] * 10.0));
}

// The invoice IDs in the order they appear in text, as "INV-001,INV-002,".
static std::string idsInOrder(const std::string& text) {
    std::string result;
    for (std::string::size_type p = text.find("INV-"); p != std::string::npos; p = text.find("INV-", p + 4)) {
        if (p + 7 <= text.size()) result += text.substr(p, 7) + ",";
    }
    return result;
}

// Prints one traversal (0 = inorder, 1 = preorder, 2 = postorder) into a string.
static std::string capture(const InvoiceBST& t, int which) {
    std::ostringstream buf;
    std::streambuf* old = std::cout.rdbuf(buf.rdbuf());
    if (which == 0) t.inorder(); else if (which == 1) t.preorder(); else t.postorder();
    std::cout.rdbuf(old);
    return buf.str();
}

// Copies the tree with toArray and returns the IDs as "INV-001,INV-002,".
static std::string arrayIds(const InvoiceBST& t) {
    int n = t.size();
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

    // BS-01 [Empty/Invalid] search INV-999 on an empty tree, then on a tree with 3 invoices
    {
        InvoiceBST t;
        Invoice out = SENTINEL;
        CHECK(!t.search("INV-999", out) && sameInv(out, SENTINEL), "BS-01 empty tree: false, out unchanged");
        const int nums[] = {2, 1, 3};
        insertAll(t, nums, 3);
        CHECK(!t.search("INV-999", out) && sameInv(out, SENTINEL), "BS-01 3-node tree: false, out unchanged");
        CHECK(t.size() == 3, "BS-01 size 3");
    }

    // BS-02 [Invalid] insert INV-001 twice
    {
        InvoiceBST t;
        Invoice a = makeInv("INV-001", 1000, 0), other = makeInv("INV-001", 5, 5), out;
        CHECK(t.insert(a) && t.size() == 1, "BS-02 first insert true, size 1");
        CHECK(!t.insert(other), "BS-02 duplicate insert false");
        CHECK(t.size() == 1 && t.search("INV-001", out) && sameInv(out, a), "BS-02 size stays 1, original kept");
    }

    // BS-03 [Single] root-only tree: insert INV-001; remove INV-001
    {
        InvoiceBST t;
        Invoice out = SENTINEL;
        t.insert(makeInv("INV-001", 1000, 0));
        CHECK(t.remove("INV-001"), "BS-03 remove the only node returns true");
        CHECK(t.size() == 0 && !t.search("INV-001", out), "BS-03 size 0, search false");
        CHECK(!t.remove("INV-001") && t.size() == 0, "BS-03 second remove false, size still 0");
        CHECK(t.insert(makeInv("INV-002", 1, 0)) && t.size() == 1, "BS-03 tree usable again after becoming empty");
    }

    // Tree used by BS-04..BS-07:        INV-050
    //                                  /        \.
    //                             INV-030      INV-070
    //                             /     \           \.
    //                        INV-020  INV-040      INV-080
    const int base[] = {50, 30, 70, 20, 40, 80};

    // BS-04 [Boundary] remove a LEAF (INV-020)
    {
        InvoiceBST t; insertAll(t, base, 6);
        Invoice out;
        CHECK(t.remove("INV-020") && t.size() == 5, "BS-04 remove leaf true, size 5");
        CHECK(!t.search("INV-020", out), "BS-04 leaf gone");
        CHECK(arrayIds(t) == "INV-030,INV-040,INV-050,INV-070,INV-080,", "BS-04 others found, inorder still sorted");
    }

    // BS-05 [Boundary] remove a node with ONE child (INV-070 has only right child INV-080)
    {
        InvoiceBST t; insertAll(t, base, 6);
        Invoice out;
        CHECK(t.remove("INV-070") && t.size() == 5, "BS-05 remove one-child node true, size 5");
        CHECK(t.search("INV-080", out) && sameInv(out, makeInv("INV-080", 8000, 800)), "BS-05 its child still found with all fields");
        CHECK(arrayIds(t) == "INV-020,INV-030,INV-040,INV-050,INV-080,", "BS-05 inorder still sorted");
    }

    // BS-06 [Boundary] remove a node with TWO children (INV-030: successor INV-040 is a leaf)
    {
        InvoiceBST t; insertAll(t, base, 6);
        CHECK(t.remove("INV-030") && t.size() == 5, "BS-06 remove two-child node true, size 5");
        CHECK(arrayIds(t) == "INV-020,INV-040,INV-050,INV-070,INV-080,", "BS-06 inorder sorted without INV-030");
        CHECK(idsInOrder(capture(t, 1)) == "INV-050,INV-040,INV-020,INV-070,INV-080,",
              "BS-06 replaced by inorder successor INV-040 (preorder 50,40,20,70,80)");
    }

    // BS-07 [Boundary] remove the ROOT of a 5-node tree
    {
        InvoiceBST t;
        const int five[] = {50, 30, 70, 20, 80};
        insertAll(t, five, 5);
        Invoice out;
        CHECK(t.remove("INV-050") && t.size() == 4, "BS-07 remove root true, size 4");
        bool all = t.search("INV-020", out) && t.search("INV-030", out) && t.search("INV-070", out) && t.search("INV-080", out);
        CHECK(all && !t.search("INV-050", out), "BS-07 all 4 others found, root gone");
        CHECK(arrayIds(t) == "INV-020,INV-030,INV-070,INV-080,", "BS-07 inorder still sorted");
    }

    // BS-08 [Normal] insert INV-003, INV-001, INV-002; toArray -> sorted by ID, full records
    {
        InvoiceBST t;
        const int nums[] = {3, 1, 2};
        insertAll(t, nums, 3);
        Invoice arr[3];
        int got = t.toArray(arr, 3);
        CHECK(got == 3, "BS-08 toArray returns 3");
        CHECK(arr[0].invoiceID == "INV-001" && arr[1].invoiceID == "INV-002" && arr[2].invoiceID == "INV-003", "BS-08 array order 001, 002, 003");
        CHECK(sameInv(arr[1], makeInv("INV-002", 200, 20)), "BS-08 copied records keep every field");
    }

    // BS-09 [Boundary] toArray with capacity smaller than size()
    {
        InvoiceBST t;
        const int nums[] = {3, 1, 2, 5, 4};
        insertAll(t, nums, 5);
        Invoice arr[4];
        arr[2] = SENTINEL; arr[3] = SENTINEL;
        int got = t.toArray(arr, 2);
        CHECK(got == 2, "BS-09 copies exactly 'capacity' (2) items");
        CHECK(arr[0].invoiceID == "INV-001" && arr[1].invoiceID == "INV-002", "BS-09 the 2 smallest IDs, in order");
        CHECK(sameInv(arr[2], SENTINEL) && sameInv(arr[3], SENTINEL), "BS-09 nothing written past capacity");
        CHECK(t.size() == 5, "BS-09 tree unchanged (size 5)");
    }

    // BS-10 [Normal] insert INV-002, INV-001, INV-003; print the three traversals
    {
        InvoiceBST t;
        const int nums[] = {2, 1, 3};
        insertAll(t, nums, 3);
        CHECK(idsInOrder(capture(t, 0)) == "INV-001,INV-002,INV-003,", "BS-10 inorder 001, 002, 003");
        CHECK(idsInOrder(capture(t, 1)) == "INV-002,INV-001,INV-003,", "BS-10 preorder 002, 001, 003");
        CHECK(idsInOrder(capture(t, 2)) == "INV-001,INV-003,INV-002,", "BS-10 postorder 001, 003, 002");
        InvoiceBST big;
        insertAll(big, base, 6);
        CHECK(idsInOrder(capture(big, 1)) == "INV-050,INV-030,INV-020,INV-040,INV-070,INV-080,", "BS-10 preorder of the 6-node tree");
        CHECK(idsInOrder(capture(big, 2)) == "INV-020,INV-040,INV-030,INV-080,INV-070,INV-050,", "BS-10 postorder of the 6-node tree");
    }

    // BS-11 [Boundary] insert INV-001..INV-010 in increasing order (chain)
    {
        InvoiceBST t;
        bool ok = true;
        for (int i = 1; i <= 10; ++i) { if (!t.insert(makeInv(idOf(i), i, 0))) ok = false; if (t.size() != i) ok = false; }
        CHECK(ok, "BS-11 10 sequential inserts, size correct after each");
        Invoice out;
        for (int i = 1; i <= 10; ++i) if (!t.search(idOf(i), out) || out.invoiceID != idOf(i)) ok = false;
        CHECK(ok, "BS-11 all 10 found (chain: search is O(n), documented limitation)");
        CHECK(idsInOrder(capture(t, 1)) == idsInOrder(capture(t, 0)), "BS-11 chain: preorder equals inorder (every node goes right)");
    }

    // BS-12 [Invalid] removing a nonexistent ID changes nothing
    {
        InvoiceBST t; insertAll(t, base, 6);
        CHECK(!t.remove("INV-999") && !t.remove("INV-045") && !t.remove(""), "BS-12 remove of missing IDs returns false");
        CHECK(t.size() == 6, "BS-12 size still 6");
        Invoice out;
        bool ok = true;
        for (int i = 0; i < 6; ++i)
            if (!t.search(idOf(base[i]), out) || !sameInv(out, makeInv(idOf(base[i]), base[i] * 100.0, base[i] * 10.0))) ok = false;
        CHECK(ok, "BS-12 every invoice still found with the same values");
        CHECK(idsInOrder(capture(t, 1)) == "INV-050,INV-030,INV-020,INV-040,INV-070,INV-080,", "BS-12 shape unchanged (same preorder)");
    }

    // BS-13 [Boundary] toArray with capacity 0 and negative capacity -> copies nothing, returns 0
    {
        InvoiceBST t; insertAll(t, base, 6);
        Invoice arr[2];
        arr[0] = SENTINEL; arr[1] = SENTINEL;
        CHECK(t.toArray(arr, 0) == 0, "BS-13 capacity 0 returns 0");
        CHECK(t.toArray(arr, -5) == 0, "BS-13 negative capacity returns 0");
        CHECK(sameInv(arr[0], SENTINEL) && sameInv(arr[1], SENTINEL), "BS-13 nothing written");
        CHECK(t.size() == 6, "BS-13 tree unchanged");
    }

    // BS-14 [Empty] traversals and toArray on an empty tree
    {
        InvoiceBST t;
        std::string in = capture(t, 0), pre = capture(t, 1), post = capture(t, 2);
        CHECK(in.find("No invoices.") != std::string::npos, "BS-14 inorder prints 'No invoices.'");
        CHECK(pre.find("No invoices.") != std::string::npos, "BS-14 preorder prints 'No invoices.'");
        CHECK(post.find("No invoices.") != std::string::npos, "BS-14 postorder prints 'No invoices.'");
        Invoice arr[1];
        arr[0] = SENTINEL;
        CHECK(t.toArray(arr, 1) == 0 && sameInv(arr[0], SENTINEL), "BS-14 toArray on empty tree returns 0, writes nothing");
        CHECK(t.size() == 0, "BS-14 size 0");
    }

    // BS-15 [Boundary] two children where the inorder successor is the IMMEDIATE right child
    // Tree: INV-050 / INV-030 (left) / INV-070 (right, no left child) / INV-080
    {
        InvoiceBST t;
        const int nums[] = {50, 30, 70, 80};
        insertAll(t, nums, 4);
        CHECK(t.remove("INV-050") && t.size() == 3, "BS-15 remove root whose successor is its right child");
        CHECK(idsInOrder(capture(t, 1)) == "INV-070,INV-030,INV-080,", "BS-15 INV-070 replaces the root, INV-080 stays its right child");
        Invoice out;
        CHECK(t.search("INV-070", out) && sameInv(out, makeInv("INV-070", 7000, 700)), "BS-15 successor keeps its own data");
        CHECK(arrayIds(t) == "INV-030,INV-070,INV-080,", "BS-15 inorder sorted");
    }

    return testSummary();
}
