
#include "test_utils.h"
#include "../include/bst.h"

#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

// Create a sample invoice
Invoice makeInvoice(const string& id) {
    Invoice inv;
    inv.invoiceID = id;
    inv.type = TYPE_SALES;
    inv.partyID = "CUST-01";
    inv.totalAmount = 1000.0;
    inv.paidAmount = 0.0;
    inv.remainingAmount = 1000.0;
    inv.date = "2026-11-28";
    return inv;
}

// Check whether an invoice exists
bool exists(InvoiceBST& tree, const string& id) {
    Invoice result;
    return tree.search(id, result);
}

// Capture traversal output and extract invoice IDs
vector<string> getTraversal(InvoiceBST& tree, int order) {
    ostringstream output;
    streambuf* oldBuffer = cout.rdbuf(output.rdbuf());

    if (order == 1)
        tree.inorder();
    else if (order == 2)
        tree.preorder();
    else
        tree.postorder();

    cout.rdbuf(oldBuffer);

    vector<string> ids;
    istringstream input(output.str());
    string line;

    while (getline(input, line)) {
        if (line.compare(0, 4, "INV-") == 0) {
            ids.push_back(line.substr(0, line.find_first_of(" \t")));
        }
    }

    return ids;
}

int main() {
    cout << "=== bst_tests ===\n";

    // BS-01: Search missing ID on empty and non-empty trees
    {
        InvoiceBST tree;
        Invoice result;

        bool emptySearch = tree.search("INV-999", result);

        tree.insert(makeInvoice("INV-001"));
        tree.insert(makeInvoice("INV-002"));
        tree.insert(makeInvoice("INV-003"));

        bool nonEmptySearch = tree.search("INV-999", result);

        CHECK(!emptySearch && !nonEmptySearch,
              "BS-01 Search missing ID returns false");
    }

    // BS-02: Duplicate insertion
    {
        InvoiceBST tree;

        bool first = tree.insert(makeInvoice("INV-001"));
        bool second = tree.insert(makeInvoice("INV-001"));

        cout << "DEBUG BS-02: "
     << "first = " << first
     << ", second = " << second
     << ", size = " << tree.size() << endl;

        CHECK(first && !second && tree.size() == 1,
              "BS-02 Duplicate insert rejected and size stays 1");
    }

    // BS-03: Remove the only root
    {
        InvoiceBST tree;

        tree.insert(makeInvoice("INV-001"));
        bool removed = tree.remove("INV-001");

        CHECK(removed &&
              tree.size() == 0 &&
              !exists(tree, "INV-001"),
              "BS-03 Remove root-only tree");
    }

    // BS-04: Remove a leaf
    {
        InvoiceBST tree;

        tree.insert(makeInvoice("INV-002"));
        tree.insert(makeInvoice("INV-001"));
        tree.insert(makeInvoice("INV-003"));

        bool removed = tree.remove("INV-001");

        Invoice arr[3];
        int copied = tree.toArray(arr, 3);

        CHECK(removed &&
              tree.size() == 2 &&
              !exists(tree, "INV-001") &&
              exists(tree, "INV-002") &&
              exists(tree, "INV-003") &&
              copied == 2 &&
              arr[0].invoiceID == "INV-002" &&
              arr[1].invoiceID == "INV-003",
              "BS-04 Remove leaf and preserve sorted order");
    }

    // BS-05: Remove a node with one child
    {
        InvoiceBST tree;

        tree.insert(makeInvoice("INV-004"));
        tree.insert(makeInvoice("INV-002"));
        tree.insert(makeInvoice("INV-003"));

        bool removed = tree.remove("INV-002");

        CHECK(removed &&
              !exists(tree, "INV-002") &&
              exists(tree, "INV-003") &&
              exists(tree, "INV-004") &&
              tree.size() == 2,
              "BS-05 Remove node with one child");
    }

    // BS-06: Remove a node with two children
    {
        InvoiceBST tree;

        tree.insert(makeInvoice("INV-004"));
        tree.insert(makeInvoice("INV-002"));
        tree.insert(makeInvoice("INV-006"));
        tree.insert(makeInvoice("INV-001"));
        tree.insert(makeInvoice("INV-003"));
        tree.insert(makeInvoice("INV-005"));
        tree.insert(makeInvoice("INV-007"));

        bool removed = tree.remove("INV-004");

        vector<string> preorder = getTraversal(tree, 2);
        Invoice arr[7];
        int copied = tree.toArray(arr, 7);

        bool sorted = copied == 6;

        for (int i = 1; i < copied; i++) {
            if (arr[i - 1].invoiceID >= arr[i].invoiceID)
                sorted = false;
        }

        CHECK(removed &&
              tree.size() == 6 &&
              !exists(tree, "INV-004") &&
              exists(tree, "INV-002") &&
              exists(tree, "INV-006") &&
              preorder.size() == 6 &&
              preorder[0] == "INV-005" &&
              sorted,
              "BS-06 Remove two-child node using inorder successor");
    }

    // BS-07: Remove the root of a five-node tree
    {
        InvoiceBST tree;

        tree.insert(makeInvoice("INV-004"));
        tree.insert(makeInvoice("INV-002"));
        tree.insert(makeInvoice("INV-006"));
        tree.insert(makeInvoice("INV-001"));
        tree.insert(makeInvoice("INV-005"));

        bool removed = tree.remove("INV-004");

        CHECK(removed &&
              tree.size() == 4 &&
              !exists(tree, "INV-004") &&
              exists(tree, "INV-001") &&
              exists(tree, "INV-002") &&
              exists(tree, "INV-005") &&
              exists(tree, "INV-006"),
              "BS-07 Remove root of five-node tree");
    }

    // BS-08: toArray returns invoices in sorted order
    {
        InvoiceBST tree;

        tree.insert(makeInvoice("INV-003"));
        tree.insert(makeInvoice("INV-001"));
        tree.insert(makeInvoice("INV-002"));

        Invoice arr[3];
        int copied = tree.toArray(arr, 3);

        CHECK(copied == 3 &&
              arr[0].invoiceID == "INV-001" &&
              arr[1].invoiceID == "INV-002" &&
              arr[2].invoiceID == "INV-003",
              "BS-08 toArray returns inorder sorted invoices");
    }

    // BS-09: Capacity smaller than tree size
    {
        InvoiceBST tree;

        tree.insert(makeInvoice("INV-001"));
        tree.insert(makeInvoice("INV-002"));
        tree.insert(makeInvoice("INV-003"));
        tree.insert(makeInvoice("INV-004"));

        Invoice arr[3];
        arr[2] = makeInvoice("GUARD");

        int copied = tree.toArray(arr, 2);

        CHECK(copied == 2 &&
              arr[0].invoiceID == "INV-001" &&
              arr[1].invoiceID == "INV-002" &&
              arr[2].invoiceID == "GUARD",
              "BS-09 toArray respects capacity without overflow");
    }

    // BS-10: Test all three traversals
    {
        InvoiceBST tree;

        tree.insert(makeInvoice("INV-002"));
        tree.insert(makeInvoice("INV-001"));
        tree.insert(makeInvoice("INV-003"));

        vector<string> in = getTraversal(tree, 1);
        vector<string> pre = getTraversal(tree, 2);
        vector<string> post = getTraversal(tree, 3);

        bool correct =
            in.size() == 3 &&
            pre.size() == 3 &&
            post.size() == 3;

        if (correct) {
            correct =
                in[0] == "INV-001" &&
                in[1] == "INV-002" &&
                in[2] == "INV-003" &&

                pre[0] == "INV-002" &&
                pre[1] == "INV-001" &&
                pre[2] == "INV-003" &&

                post[0] == "INV-001" &&
                post[1] == "INV-003" &&
                post[2] == "INV-002";
        }

        CHECK(correct,
              "BS-10 Inorder, preorder and postorder");
    }

    // BS-11: Sequential IDs create a right-skewed chain
    {
        InvoiceBST tree;
        bool inserted = true;

        for (int i = 1; i <= 10; i++) {
           string id = string("INV-0") + (i < 10 ? "0" : "") + to_string(i);
            if (!tree.insert(makeInvoice(id)))
                inserted = false;
        }

        bool allFound = true;

        for (int i = 1; i <= 10; i++) {
           string id = string("INV-0") + (i < 10 ? "0" : "") + to_string(i);

            if (!exists(tree, id))
                allFound = false;
        }

        vector<string> in = getTraversal(tree, 1);

        CHECK(inserted &&
              allFound &&
              tree.size() == 10 &&
              in.size() == 10 &&
              in.front() == "INV-001" &&
              in.back() == "INV-010",
              "BS-11 Sequential IDs create a chain (O(n) limitation)");
    }

    return testSummary();
}
