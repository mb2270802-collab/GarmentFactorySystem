// sorting_tests.cpp  -  OWNER: Wadaa Mahmoud (Merge Sort, Algorithm category)
// Case IDs match tests/TEST_CASES.md (record the actual result there).
// Compile command: see tests/README.md
// Required order: remainingAmount DESCENDING (largest first); STABLE on equal balances.
#include "test_utils.h"
#include "../include/sorting.h"
#include <cmath>
#include <cstdlib>
#include <sstream>

static Invoice makeInv(const std::string& id, double remaining) {
    Invoice x;
    x.invoiceID = id;
    x.type = TYPE_SALES;
    x.partyID = "CUST-01";
    x.totalAmount = remaining + 100;
    x.paidAmount = 100;
    x.remainingAmount = remaining;
    x.date = "2026-11-20";
    return x;
}

static bool sameInv(const Invoice& a, const Invoice& b) {
    return a.invoiceID == b.invoiceID && a.type == b.type && a.partyID == b.partyID &&
           std::fabs(a.totalAmount - b.totalAmount) < 1e-9 &&
           std::fabs(a.paidAmount - b.paidAmount) < 1e-9 &&
           std::fabs(a.remainingAmount - b.remainingAmount) < 1e-9 && a.date == b.date;
}

static std::string idOf(int i) {
    std::ostringstream os;
    os << "INV-" << (i < 100 ? "0" : "") << (i < 10 ? "0" : "") << i;
    return os.str();
}

// Builds INV-001.. with the given balances (IDs in increasing order = original order).
static void build(Invoice arr[], const double bal[], int n) {
    for (int i = 0; i < n; ++i) arr[i] = makeInv(idOf(i + 1), bal[i]);
}

static bool balancesAre(const Invoice arr[], const double expect[], int n) {
    for (int i = 0; i < n; ++i) {
        if (std::fabs(arr[i].remainingAmount - expect[i]) > 1e-9) return false;
    }
    return true;
}

// Non-increasing balances, and IDs increase inside each group of equal balances (stability,
// because every input in this file starts in increasing ID order).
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

    // SO-01 [Empty] mergeSortByRemaining(arr, 0) -> no crash, nothing changes
    {
        Invoice arr[1] = { makeInv("INV-001", 5) };
        mergeSortByRemaining(arr, 0);
        CHECK(sameInv(arr[0], makeInv("INV-001", 5)), "SO-01 n = 0: no crash, array untouched");
    }

    // SO-02 [Single] one invoice -> unchanged
    {
        Invoice arr[1] = { makeInv("INV-001", 700) };
        mergeSortByRemaining(arr, 1);
        CHECK(sameInv(arr[0], makeInv("INV-001", 700)), "SO-02 single element unchanged");
    }

    // SO-03 [Normal] 500, 9000, 1200, 0, 3000 -> 9000, 3000, 1200, 500, 0
    {
        const double in[]  = {500, 9000, 1200, 0, 3000};
        const double out[] = {9000, 3000, 1200, 500, 0};
        Invoice arr[5];
        build(arr, in, 5);
        mergeSortByRemaining(arr, 5);
        CHECK(balancesAre(arr, out, 5), "SO-03 largest balance first");
        CHECK(arr[0].invoiceID == "INV-002" && arr[4].invoiceID == "INV-004",
              "SO-03 IDs moved with their balances");
    }

    // SO-04 [Boundary] already sorted descending -> unchanged
    {
        const double in[] = {9000, 3000, 1200, 500, 0};
        Invoice arr[5];
        Invoice copy[5];
        build(arr, in, 5);
        build(copy, in, 5);
        mergeSortByRemaining(arr, 5);
        bool same = true;
        for (int i = 0; i < 5; ++i) {
            if (!sameInv(arr[i], copy[i])) same = false;
        }
        CHECK(same, "SO-04 already-sorted input unchanged");
    }

    // SO-05 [Boundary] sorted ascending -> fully reversed to descending
    {
        const double in[]  = {0, 500, 1200, 3000, 9000};
        const double out[] = {9000, 3000, 1200, 500, 0};
        Invoice arr[5];
        build(arr, in, 5);
        mergeSortByRemaining(arr, 5);
        CHECK(balancesAre(arr, out, 5), "SO-05 ascending input reversed");
        CHECK(arr[0].invoiceID == "INV-005" && arr[4].invoiceID == "INV-001",
              "SO-05 IDs reversed with balances");
    }

    // SO-06 [Normal] ties: INV-001=700, INV-002=700, INV-003=900 -> INV-003, INV-001, INV-002
    {
        const double in[] = {700, 700, 900};
        Invoice arr[3];
        build(arr, in, 3);
        mergeSortByRemaining(arr, 3);
        CHECK(arr[0].invoiceID == "INV-003" && arr[1].invoiceID == "INV-001" &&
              arr[2].invoiceID == "INV-002",
              "SO-06 stable: equal balances keep ID order");
    }

    // SO-07 [Boundary] odd count (5) and even count (6)
    {
        const double odd[]     = {3, 1, 4, 1, 5};
        const double oddOut[]  = {5, 4, 3, 1, 1};
        const double even[]    = {2, 7, 1, 8, 2, 8};
        const double evenOut[] = {8, 8, 7, 2, 2, 1};
        Invoice a[5];
        Invoice b[6];
        build(a, odd, 5);
        build(b, even, 6);
        mergeSortByRemaining(a, 5);
        mergeSortByRemaining(b, 6);
        CHECK(balancesAre(a, oddOut, 5) && sortedAndStable(a, 5),
              "SO-07 odd count sorted (and stable)");
        CHECK(balancesAre(b, evenOut, 6) && sortedAndStable(b, 6),
              "SO-07 even count sorted (and stable)");
    }

    // SO-08 [Algorithm] complete records stay together after sorting (not only balances)
    {
        Invoice arr[4];
        Invoice orig[4];
        const char* types[]   = {"SALES", "PURCHASE", "SALES", "PURCHASE"};
        const char* parties[] = {"CUST-01", "SUP-01", "CUST-02", "SUP-02"};
        const double rem[]    = {100, 400, 300, 200};
        for (int i = 0; i < 4; ++i) {
            arr[i].invoiceID = idOf(i + 1);
            arr[i].type = types[i];
            arr[i].partyID = parties[i];
            arr[i].totalAmount = rem[i] + (i + 1) * 1000;
            arr[i].paidAmount = (i + 1) * 1000;
            arr[i].remainingAmount = rem[i];
            std::ostringstream d;
            d << "2026-11-0" << (i + 1);
            arr[i].date = d.str();
            orig[i] = arr[i];
        }
        mergeSortByRemaining(arr, 4);
        // expected order by balance: INV-002 (400), INV-003 (300), INV-004 (200), INV-001 (100)
        CHECK(sameInv(arr[0], orig[1]) && sameInv(arr[1], orig[2]) &&
              sameInv(arr[2], orig[3]) && sameInv(arr[3], orig[0]),
              "SO-08 every field (type, party, totals, date) moved together with its invoice");
    }

    // SO-09 [Algorithm] larger stable test: 12 invoices, three groups of equal balances
    {
        const double in[] = {500, 900, 500, 0, 900, 500, 0, 900, 250, 500, 0, 250};
        Invoice arr[12];
        build(arr, in, 12);
        mergeSortByRemaining(arr, 12);
        std::string order;
        for (int i = 0; i < 12; ++i) order += arr[i].invoiceID.substr(4) + ",";
        CHECK(order == "002,005,008,001,003,006,010,009,012,004,007,011,",
              "SO-09 ties keep original order inside every group (900s, 500s, 250s, 0s)");
    }

    // SO-10 [Algorithm] reasonably large input (999 invoices, pseudo-random balances with many ties)
    {
        const int N = 999;
        Invoice* arr = new Invoice[N];
        unsigned int seed = 12345;
        double sum = 0;
        for (int i = 0; i < N; ++i) {
            seed = seed * 1103515245u + 12345u;
            double bal = (double)((seed >> 16) % 50) * 100.0;   // only 50 different values -> many ties
            arr[i] = makeInv(idOf(i + 1), bal);
            sum += bal;
        }
        mergeSortByRemaining(arr, N);
        double after = 0;
        bool allIds = true;
        for (int i = 0; i < N; ++i) after += arr[i].remainingAmount;
        // every ID appears exactly once (IDs are 001..999, so check with a seen-table of bools)
        bool* seen = new bool[N + 1];
        for (int i = 0; i <= N; ++i) seen[i] = false;
        for (int i = 0; i < N; ++i) {
            int k = std::atoi(arr[i].invoiceID.substr(4).c_str());
            if (k < 1 || k > N || seen[k]) allIds = false;
            else seen[k] = true;
        }
        CHECK(sortedAndStable(arr, N), "SO-10 999 items: descending and stable");
        CHECK(allIds && std::fabs(sum - after) < 1e-6, "SO-10 no invoice lost or duplicated");
        delete[] seen;
        delete[] arr;
    }

    return testSummary();
}
