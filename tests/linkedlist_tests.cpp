#include "test_utils.h"
#include "../include/linkedlist.h"

using namespace std;

static Supplier createSupplier(const string& id, const string& name, const string& phone) {
    Supplier s;
    s.supplierID = id;
    s.name = name;
    s.phone = phone;
    return s;
}

static string captureDisplay(const SupplierList& list) {
    ostringstream output;
    streambuf* oldCout = cout.rdbuf(output.rdbuf());
    list.display();
    cout.rdbuf(oldCout);
    return output.str();
}

int main() {
    cout << "=== linkedlist_tests ===\n";
    Supplier result;

    {
        SupplierList list;
        CHECK(list.isEmpty() && list.size() == 0, "LL-01 new list is empty");
        CHECK(!list.search("SUP-01", result), "LL-01 search on empty list returns false");
        CHECK(!list.remove("SUP-01"), "LL-01 remove on empty list returns false");
        CHECK(captureDisplay(list) == "No suppliers.\n", "LL-01 display prints 'No suppliers.'");
    }

    SupplierList list;

    CHECK(list.insert(createSupplier("SUP-01", "Ahmed", "01011111111")) && list.size() == 1 && !list.isEmpty(),
          "LL-02 insert first supplier, size 1");
    CHECK(list.search("SUP-01", result) && result.supplierID == "SUP-01" && result.name == "Ahmed" &&
          result.phone == "01011111111", "LL-02 search returns every field");

    CHECK(!list.insert(createSupplier("SUP-01", "Mohamed", "01022222222")) && list.size() == 1 &&
          list.search("SUP-01", result) && result.name == "Ahmed", "LL-03 duplicate ID rejected, original kept");

    result.supplierID = "UNCHANGED";
    CHECK(!list.search("SUP-99", result) && result.supplierID == "UNCHANGED", "LL-04 search missing supplier: false, result unchanged");

    list.insert(createSupplier("SUP-02", "Mariam", "01033333333"));
    list.insert(createSupplier("SUP-03", "Sara", "01044444444"));
    CHECK(list.remove("SUP-01") && list.size() == 2, "LL-05 remove head, size 2");
    CHECK(!list.search("SUP-01", result) && list.search("SUP-02", result) && list.search("SUP-03", result),
          "LL-05 head gone, the other two remain");

    CHECK(list.remove("SUP-02") && list.size() == 1, "LL-06 remove middle, size 1");
    CHECK(!list.search("SUP-02", result) && list.search("SUP-03", result), "LL-06 middle gone, SUP-03 remains");

    {
        SupplierList tailList;
        tailList.insert(createSupplier("A", "Alpha", "111"));
        tailList.insert(createSupplier("B", "Beta", "222"));
        tailList.insert(createSupplier("C", "Gamma", "333"));
        CHECK(tailList.remove("C") && tailList.size() == 2, "LL-07 remove tail C, size 2");
        CHECK(tailList.insert(createSupplier("D", "Delta", "444")) && tailList.size() == 3 && !tailList.search("C", result),
              "LL-07 insert D after removing the tail");
        string out = captureDisplay(tailList);
        size_t posA = out.find("Alpha"), posB = out.find("Beta"), posD = out.find("Delta");
        CHECK(posA != string::npos && posB != string::npos && posD != string::npos && posA < posB && posB < posD,
              "LL-07 display order A, B, D (tail pointer was updated)");
    }

    {
        SupplierList singleList;
        singleList.insert(createSupplier("SUP-10", "Single", "01077777777"));
        CHECK(singleList.remove("SUP-10") && singleList.isEmpty() && singleList.size() == 0 &&
              !singleList.search("SUP-10", result), "LL-08 remove the only supplier: list empty");
        CHECK(singleList.insert(createSupplier("SUP-11", "Again", "01088888888")) && singleList.size() == 1 &&
              singleList.search("SUP-11", result) && result.name == "Again", "LL-08 insert works again after the list became empty");
    }

    CHECK(!list.remove("SUP-99") && list.size() == 1 && list.search("SUP-03", result), "LL-09 remove missing supplier: false, list unchanged");

    string out = captureDisplay(list);
    CHECK(out.find("SUP-03") != string::npos && out.find("Sara") != string::npos && out.find("01044444444") != string::npos,
          "LL-10 display shows ID, name and phone");

    return testSummary();
}
