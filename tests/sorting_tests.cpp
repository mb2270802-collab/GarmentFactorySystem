#include "test_utils.h"
#include "../include/sorting.h"
#include <cstdlib>

static Invoice makeInv(const std::string& id, double remaining) {
    Invoice x;
    x.invoiceID = id; x.type = TYPE_SALES; x.partyID = "CUST-01";
    x.totalAmount = remaining + 100; x.paidAmount = 100; x.remainingAmount = remaining;
    x.date = "2026-11-20";
    return x;
}

static void build(Invoice arr[], const double bal[], int n) {
    for (int i = 0; i < n; ++i) arr[i] = makeInv(idOf(i + 1), bal[i]);
}

static bool balancesAre(const Invoice arr[], const double expect[], int n) {
    for (int i = 0; i < n; ++i) if (!near(arr[i].remainingAmount, expect[i])) return false;
    return true;
}

static bool sortedAndStable(const Invoice arr[], int n) {
    for (int i = 1; i < n; ++i) {
        if (arr[i - 1].remainingAmount < arr[i].remainingAmount - MONEY_EPS) return false;
        if (std::fabs(arr[i - 1].remainingAmount - arr[i].remainingAmount) < MONEY_EPS &&
            !(arr[i - 1].invoiceID < arr[i].invoiceID)) return false;
    }
    return true;
}

int main() {
    std::cout << "=== sorting_tests ===\n";

    {
        Invoice arr[1] = { makeInv("INV-001", 5) };
        mergeSortByRemaining(arr, 0);
        CHECK(sameInv(arr[0], makeInv("INV-001", 5)), "SO-01 n = 0: no crash, array untouched");
    }

    {
        Invoice arr[1] = { makeInv("INV-001", 700) };
        mergeSortByRemaining(arr, 1);
        CHECK(sameInv(arr[0], makeInv("INV-001", 700)), "SO-02 single element unchanged");
    }

    {
        const double in[] = {500, 9000, 1200, 0, 3000}, out[] = {9000, 3000, 1200, 500, 0};
        Invoice arr[5]; build(arr, in, 5);
        mergeSortByRemaining(arr, 5);
        CHECK(balancesAre(arr, out, 5), "SO-03 largest balance first");
        CHECK(arr[0].invoiceID == "INV-002" && arr[4].invoiceID == "INV-004", "SO-03 IDs moved with their balances");
    }

    {
        const double in[] = {9000, 3000, 1200, 500, 0};
        Invoice arr[5], copy[5]; build(arr, in, 5); build(copy, in, 5);
        mergeSortByRemaining(arr, 5);
        bool same = true;
        for (int i = 0; i < 5; ++i) if (!sameInv(arr[i], copy[i])) same = false;
        CHECK(same, "SO-04 already-sorted input unchanged");
    }

    {
        const double in[] = {0, 500, 1200, 3000, 9000}, out[] = {9000, 3000, 1200, 500, 0};
        Invoice arr[5]; build(arr, in, 5);
        mergeSortByRemaining(arr, 5);
        CHECK(balancesAre(arr, out, 5) && arr[0].invoiceID == "INV-005" && arr[4].invoiceID == "INV-001",
              "SO-05 ascending input reversed, IDs moved with balances");
    }

    {
        const double in[] = {700, 700, 900};
        Invoice arr[3]; build(arr, in, 3);
        mergeSortByRemaining(arr, 3);
        CHECK(arr[0].invoiceID == "INV-003" && arr[1].invoiceID == "INV-001" && arr[2].invoiceID == "INV-002",
              "SO-06 stable: equal balances keep ID order");
    }

    {
        const double in[] = {2, 7, 1, 8, 2, 8}, out[] = {8, 8, 7, 2, 2, 1};
        Invoice arr[6]; build(arr, in, 6);
        mergeSortByRemaining(arr, 6);
        CHECK(balancesAre(arr, out, 6) && sortedAndStable(arr, 6), "SO-07 even count sorted and stable");
    }

    {
        const int n = 999;
        Invoice* arr = new Invoice[n];
        unsigned int seed = 12345;
        double sum = 0;
        for (int i = 0; i < n; ++i) {
            seed = seed * 1103515245u + 12345u;
            double bal = static_cast<double>((seed >> 16) % 50) * 100.0;
            arr[i] = makeInv(idOf(i + 1), bal);
            sum += bal;
        }
        mergeSortByRemaining(arr, n);
        double after = 0;
        bool allIds = true;
        bool* seen = new bool[n + 1];
        for (int i = 0; i <= n; ++i) seen[i] = false;
        for (int i = 0; i < n; ++i) {
            after += arr[i].remainingAmount;
            int k = std::atoi(arr[i].invoiceID.substr(4).c_str());
            if (k < 1 || k > n || seen[k]) allIds = false; else seen[k] = true;
        }
        CHECK(sortedAndStable(arr, n), "SO-08 999 items: descending and stable");
        CHECK(allIds && near(sum, after), "SO-08 no invoice lost or duplicated");
        delete[] seen;
        delete[] arr;
    }

    return testSummary();
}
