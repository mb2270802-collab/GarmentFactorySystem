#include "test_utils.h"
#include "../include/sorting.h"
#include <cmath>
#include <sstream>

static Invoice makeInv(const std::string& id, double remaining) {
    Invoice x;
    x.invoiceID = id; x.type = TYPE_SALES; x.partyID = "CUST-01";
    x.totalAmount = remaining + 100; x.paidAmount = 100; x.remainingAmount = remaining;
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

static void build(Invoice arr[], const double bal[], int n) {
    for (int i = 0; i < n; ++i) arr[i] = makeInv(idOf(i + 1), bal[i]);
}

static bool balancesAre(const Invoice arr[], const double expect[], int n) {
    for (int i = 0; i < n; ++i) if (std::fabs(arr[i].remainingAmount - expect[i]) > 1e-9) return false;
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
        const double in[] = {700, 700, 900};
        Invoice arr[3]; build(arr, in, 3);
        mergeSortByRemaining(arr, 3);
        CHECK(arr[0].invoiceID == "INV-003" && arr[1].invoiceID == "INV-001" && arr[2].invoiceID == "INV-002",
              "SO-06 stable: equal balances keep ID order");
    }

    {
        const double odd[] = {3, 1, 4, 1, 5}, oddOut[] = {5, 4, 3, 1, 1};
        const double even[] = {2, 7, 1, 8, 2, 8}, evenOut[] = {8, 8, 7, 2, 2, 1};
        Invoice a[5], b[6]; build(a, odd, 5); build(b, even, 6);
        mergeSortByRemaining(a, 5); mergeSortByRemaining(b, 6);
        CHECK(balancesAre(a, oddOut, 5) && sortedAndStable(a, 5), "SO-07 odd count sorted (and stable)");
        CHECK(balancesAre(b, evenOut, 6) && sortedAndStable(b, 6), "SO-07 even count sorted (and stable)");
    }

    {
        Invoice arr[4], orig[4];
        const char* types[] = {"SALES", "PURCHASE", "SALES", "PURCHASE"};
        const char* parties[] = {"CUST-01", "SUP-01", "CUST-02", "SUP-02"};
        const double rem[] = {100, 400, 300, 200};
        for (int i = 0; i < 4; ++i) {
            arr[i].invoiceID = idOf(i + 1); arr[i].type = types[i]; arr[i].partyID = parties[i];
            arr[i].totalAmount = rem[i] + (i + 1) * 1000; arr[i].paidAmount = (i + 1) * 1000;
            arr[i].remainingAmount = rem[i];
            std::ostringstream d; d << "2026-11-0" << (i + 1); arr[i].date = d.str();
            orig[i] = arr[i];
        }
        mergeSortByRemaining(arr, 4);
        CHECK(sameInv(arr[0], orig[1]) && sameInv(arr[1], orig[2]) && sameInv(arr[2], orig[3]) && sameInv(arr[3], orig[0]),
              "SO-08 every field (type, party, totals, date) moved together with its invoice");
    }



    return testSummary();
}
