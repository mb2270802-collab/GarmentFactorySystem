#include "test_utils.h"
#include "../include/linkedlist.h"

#include <iostream>
#include <sstream>
#include <string>

using namespace std;

Supplier createSupplier(string id, string name, string phone) {
    Supplier s;
    s.supplierID = id;
    s.name = name;
    s.phone = phone;
    return s;
}

string captureDisplay(SupplierList& list) {
    ostringstream output;
    streambuf* oldCout = cout.rdbuf(output.rdbuf());
    list.display();
    cout.rdbuf(oldCout);
    return output.str();
}

int main() {
    SupplierList list;
    Supplier result;

    CHECK(list.isEmpty() == true, "LL-01: Empty list");
    CHECK(list.size() == 0, "LL-01: Empty size");
    CHECK(list.search("SUP-01", result) == false, "LL-01: Search empty list");
    CHECK(list.remove("SUP-01") == false, "LL-01: Remove from empty list");

    Supplier s1 = createSupplier("SUP-01", "Ahmed", "01011111111");

    CHECK(list.insert(s1), "LL-02: Insert supplier");
    CHECK(list.size() == 1 && !list.isEmpty(), "LL-02: Size and non-empty state");
    CHECK(list.search("SUP-01", result) && result.supplierID == "SUP-01" &&
          result.name == "Ahmed" && result.phone == "01011111111",
          "LL-02: Search returns the supplier data");

    Supplier duplicate = createSupplier("SUP-01", "Mohamed", "01022222222");

    CHECK(list.insert(duplicate) == false, "LL-03: Reject duplicate ID");
    CHECK(list.size() == 1, "LL-03: Size unchanged");

    result.supplierID = "UNCHANGED";

    CHECK(list.search("SUP-99", result) == false, "LL-04: Search missing supplier");
    CHECK(result.supplierID == "UNCHANGED", "LL-04: Result unchanged");

    Supplier s2 = createSupplier("SUP-02", "Mariam", "01033333333");

    CHECK(list.insert(s2) == true, "LL-05 setup: Insert second supplier");
    CHECK(list.size() == 2, "LL-05 setup: Check size after second insert");

    Supplier s3 = createSupplier("SUP-03", "Sara", "01044444444");

    CHECK(list.insert(s3) == true, "LL-05 setup: Insert third supplier");
    CHECK(list.size() == 3, "LL-05 setup: Check size after third insert");

    CHECK(list.remove("SUP-01") && list.size() == 2, "LL-05: Remove head and update size");
    CHECK(!list.search("SUP-01", result) && list.search("SUP-02", result) &&
          list.search("SUP-03", result), "LL-05: Other suppliers remain");

    CHECK(list.remove("SUP-02") == true, "LL-06: Remove middle");
    CHECK(list.size() == 1, "LL-06: Check size");
    CHECK(list.search("SUP-02", result) == false, "LL-06: Middle removed");
    CHECK(list.search("SUP-03", result) == true, "LL-06: Remaining supplier exists");
    CHECK(list.remove("SUP-99") == false, "LL-06: Remove missing supplier");
    CHECK(list.size() == 1 && list.search("SUP-03", result), "LL-06: List unchanged");

    SupplierList tailList;

    CHECK(tailList.insert(createSupplier("A", "Alpha", "111")) == true, "LL-07: Insert A");
    CHECK(tailList.insert(createSupplier("B", "Beta", "222")) == true, "LL-07: Insert B");
    CHECK(tailList.insert(createSupplier("C", "Gamma", "333")) == true, "LL-07: Insert C");

    CHECK(tailList.remove("C") == true, "LL-07: Remove tail C");
    CHECK(tailList.insert(createSupplier("D", "Delta", "444")) == true, "LL-07: Insert D");

    CHECK(tailList.size() == 3 && tailList.search("A", result) &&
          tailList.search("B", result) && !tailList.search("C", result) &&
          tailList.search("D", result), "LL-07: Tail removal and reinsertion keep the list correct");
    string tailOutput = captureDisplay(tailList);
    size_t posA = tailOutput.find("Alpha");
    size_t posB = tailOutput.find("Beta");
    size_t posD = tailOutput.find("Delta");
    CHECK(posA != string::npos && posB != string::npos && posD != string::npos &&
          posA < posB && posB < posD, "LL-07: Supplier order is preserved");

    SupplierList singleList;

    CHECK(singleList.insert(createSupplier("SUP-10", "Single", "01077777777")) == true, "LL-08: Insert the only supplier");
    CHECK(singleList.size() == 1, "LL-08: Size is 1");

    CHECK(singleList.remove("SUP-10") == true, "LL-08: Remove the only supplier");
    CHECK(singleList.isEmpty() == true, "LL-08: List is empty after removal");
    CHECK(singleList.size() == 0, "LL-08: Size is 0 after removal");
    CHECK(singleList.search("SUP-10", result) == false, "LL-08: Removed supplier not found");

    CHECK(singleList.insert(createSupplier("SUP-11", "Again", "01088888888")) == true, "LL-08: Insert after removing the only node");
    CHECK(singleList.size() == 1, "LL-08: Size is 1 after reinsertion");
    CHECK(singleList.search("SUP-11", result) == true && result.name == "Again", "LL-08: Search finds the reinserted supplier");

    Supplier s4 = createSupplier("SUP-04", "Omar", "01055555555");
    Supplier s5 = createSupplier("SUP-05", "Nour", "01066666666");

    CHECK(list.insert(s4), "LL-09 setup: Insert SUP-04");
    CHECK(list.insert(s5), "LL-09 setup: Insert SUP-05 after it");
    CHECK(list.size() == 3, "LL-09 setup: Check size");

    CHECK(list.remove("SUP-04"), "LL-09: Remove a middle supplier");
    CHECK(list.size() == 2, "LL-09: Check size after removing the middle node");
    CHECK(list.search("SUP-03", result) && list.search("SUP-05", result) &&
          !list.search("SUP-04", result), "LL-09: Other suppliers remain in order");

    Supplier s6 = createSupplier("SUP-06", "Mona", "01077777777");

    CHECK(list.insert(s6), "LL-09: Insert after removing a middle node");
    CHECK(list.size() == 3, "LL-09: Check size after reinsertion");
    CHECK(list.search("SUP-06", result) && result.name == "Mona",
          "LL-09: Search finds the reinserted supplier");


    string displayOutput = captureDisplay(list);

    CHECK(displayOutput.find("SUP-03") != string::npos &&
          displayOutput.find("Sara") != string::npos &&
          displayOutput.find("01044444444") != string::npos &&
          displayOutput.find("SUP-05") != string::npos &&
          displayOutput.find("Nour") != string::npos &&
          displayOutput.find("01066666666") != string::npos &&
          displayOutput.find("SUP-06") != string::npos &&
          displayOutput.find("Mona") != string::npos &&
          displayOutput.find("01077777777") != string::npos,
          "LL-10: Display shows supplier IDs, names and phones");
    SupplierList emptyList;
    CHECK(captureDisplay(emptyList) == "No suppliers.\n", "LL-10: Empty list message");

    return testSummary();
}
