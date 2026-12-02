
#include "test_utils.h"
#include "../include/linkedlist.h"

#include <iostream>
#include <sstream>
#include <string>

using namespace std;

// Helper function to create a Supplier
Supplier createSupplier(string id, string name, string phone) {
    Supplier s;

    s.supplierID = id;
    s.name = name;
    s.phone = phone;

    return s;
}

// Helper function to capture display output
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

    // LL-01: Empty list
    CHECK(list.isEmpty() == true, "LL-01: Empty list");
    CHECK(list.size() == 0, "LL-01: Empty size");
    CHECK(list.search("SUP-01", result) == false, "LL-01: Search empty list");
    CHECK(list.remove("SUP-01") == false, "LL-01: Remove from empty list");


    // LL-02: Insert one supplier
    Supplier s1 = createSupplier(
        "SUP-01", "Ahmed", "01011111111"
    );

    CHECK(list.insert(s1) == true, "LL-02: Insert supplier");
    CHECK(list.size() == 1, "LL-02: Check size");
    CHECK(list.isEmpty() == false, "LL-02: Check not empty");

    CHECK(list.search("SUP-01", result) == true, "LL-02: Search supplier");
    CHECK(result.supplierID == "SUP-01", "LL-02: Check supplier ID");
    CHECK(result.name == "Ahmed", "LL-02: Check supplier name");
    CHECK(result.phone == "01011111111", "LL-02: Check supplier phone");


    // LL-03: Duplicate ID
    Supplier duplicate = createSupplier(
        "SUP-01", "Mohamed", "01022222222"
    );

    CHECK(list.insert(duplicate) == false, "LL-03: Reject duplicate ID");
    CHECK(list.size() == 1, "LL-03: Size unchanged");


    // LL-04: Search for missing supplier
    result.supplierID = "UNCHANGED";

    CHECK(list.search("SUP-99", result) == false, "LL-04: Search missing supplier");
    CHECK(result.supplierID == "UNCHANGED", "LL-04: Result unchanged");


    // Insert second supplier
    Supplier s2 = createSupplier(
        "SUP-02", "Mariam", "01033333333"
    );

    CHECK(list.insert(s2) == true, "Insert second supplier");
    CHECK(list.size() == 2, "Check size after second insert");


    // Insert third supplier
    Supplier s3 = createSupplier(
        "SUP-03", "Sara", "01044444444"
    );

    CHECK(list.insert(s3) == true, "Insert third supplier");
    CHECK(list.size() == 3, "Check size after third insert");


    // LL-05: Remove HEAD
    CHECK(list.remove("SUP-01") == true, "LL-05: Remove head");
    CHECK(list.size() == 2, "LL-05: Check size");
    CHECK(list.search("SUP-01", result) == false, "LL-05: Head removed");
    CHECK(list.search("SUP-02", result) == true, "LL-05: Second supplier exists");
    CHECK(list.search("SUP-03", result) == true, "LL-05: Third supplier exists");


    // LL-06: Remove MIDDLE
    CHECK(list.remove("SUP-02") == true, "LL-06: Remove middle");
    CHECK(list.size() == 1, "LL-06: Check size");
    CHECK(list.search("SUP-02", result) == false, "LL-06: Middle removed");
    CHECK(list.search("SUP-03", result) == true, "LL-06: Remaining supplier exists");


    // LL-07: Remove TAIL, then insert D
    SupplierList tailList;

    CHECK(tailList.insert(createSupplier("A", "Alpha", "111")) == true,
          "LL-07: Insert A");
    CHECK(tailList.insert(createSupplier("B", "Beta", "222")) == true,
          "LL-07: Insert B");
    CHECK(tailList.insert(createSupplier("C", "Gamma", "333")) == true,
          "LL-07: Insert C");

    CHECK(tailList.remove("C") == true, "LL-07: Remove tail C");
    CHECK(tailList.insert(createSupplier("D", "Delta", "444")) == true,
          "LL-07: Insert D");

    CHECK(tailList.size() == 3, "LL-07: Check size");
    CHECK(tailList.search("A", result) == true, "LL-07: A exists");
    CHECK(tailList.search("B", result) == true, "LL-07: B exists");
    CHECK(tailList.search("C", result) == false, "LL-07: C removed");
    CHECK(tailList.search("D", result) == true, "LL-07: D exists");

    string tailOutput = captureDisplay(tailList);

    size_t posA = tailOutput.find("Alpha");
    size_t posB = tailOutput.find("Beta");
    size_t posD = tailOutput.find("Delta");

    CHECK(posA != string::npos && posB != string::npos &&
          posD != string::npos && posA < posB && posB < posD,
          "LL-07: Check supplier order");


    // LL-08: Remove the ONLY node, then insert again (fresh list)
    SupplierList singleList;

    CHECK(singleList.insert(createSupplier("SUP-10", "Single", "01077777777")) == true,
          "LL-08: Insert the only supplier");
    CHECK(singleList.size() == 1, "LL-08: Size is 1");

    CHECK(singleList.remove("SUP-10") == true, "LL-08: Remove the only supplier");
    CHECK(singleList.isEmpty() == true, "LL-08: List is empty after removal");
    CHECK(singleList.size() == 0, "LL-08: Size is 0 after removal");
    CHECK(singleList.search("SUP-10", result) == false, "LL-08: Removed supplier not found");

    CHECK(singleList.insert(createSupplier("SUP-11", "Again", "01088888888")) == true,
          "LL-08: Insert after removing the only node");
    CHECK(singleList.size() == 1, "LL-08: Size is 1 after reinsertion");
    CHECK(singleList.search("SUP-11", result) == true && result.name == "Again",
          "LL-08: Search finds the reinserted supplier");


    // Setup for LL-09 and LL-10: remove the tail of a 2-node list, then insert again
    Supplier s4 = createSupplier(
        "SUP-04", "Omar", "01055555555"
    );

    CHECK(list.insert(s4) == true, "LL-09 setup: Insert supplier");
    CHECK(list.size() == 2, "LL-09 setup: Check size");

    CHECK(list.remove("SUP-04") == true, "LL-09 setup: Remove supplier");
    CHECK(list.size() == 1, "LL-09 setup: Check size after removal");
    CHECK(list.isEmpty() == false, "LL-09 setup: List still has one supplier");

    Supplier s5 = createSupplier(
        "SUP-05", "Nour", "01066666666"
    );

    CHECK(list.insert(s5) == true, "LL-09 setup: Insert after removing a node");
    CHECK(list.size() == 2, "LL-09 setup: Check size after reinsertion");

    CHECK(list.search("SUP-05", result) == true, "LL-09 setup: Search reinserted supplier");


    // LL-09: Remove missing supplier
    CHECK(list.remove("SUP-99") == false, "LL-09: Remove missing supplier");
    CHECK(list.size() == 2, "LL-09: Size unchanged");
    CHECK(list.search("SUP-05", result) == true, "LL-09: Existing supplier remains");


    // LL-10: Display Verification
    string displayOutput = captureDisplay(list);

    CHECK(displayOutput.find("SUP-03") != string::npos,
          "LL-10: Check supplier ID");
    CHECK(displayOutput.find("Sara") != string::npos,
          "LL-10: Check supplier name");
    CHECK(displayOutput.find("01044444444") != string::npos,
          "LL-10: Check supplier phone");

    CHECK(displayOutput.find("SUP-05") != string::npos,
          "LL-10: Check second supplier ID");
    CHECK(displayOutput.find("Nour") != string::npos,
          "LL-10: Check second supplier name");
    CHECK(displayOutput.find("01066666666") != string::npos,
          "LL-10: Check second supplier phone");

    SupplierList emptyList;
    string emptyOutput = captureDisplay(emptyList);

    CHECK(emptyOutput == "No suppliers.\n",
          "LL-10: Check empty list display");


    // LL-11: Remove Tail Then Insert Regression Test
    SupplierList regressionList;

    CHECK(regressionList.insert(createSupplier("A", "Alpha", "111")) == true,
          "LL-11: Insert A");
    CHECK(regressionList.insert(createSupplier("B", "Beta", "222")) == true,
          "LL-11: Insert B");
    CHECK(regressionList.insert(createSupplier("C", "Gamma", "333")) == true,
          "LL-11: Insert C");

    CHECK(regressionList.remove("C") == true,
          "LL-11: Remove tail C");

    CHECK(regressionList.insert(createSupplier("D", "Delta", "444")) == true,
          "LL-11: Insert D");

    CHECK(regressionList.size() == 3,
          "LL-11: Check size");

    CHECK(regressionList.search("A", result) == true,
          "LL-11: A exists");
    CHECK(regressionList.search("B", result) == true,
          "LL-11: B exists");
    CHECK(regressionList.search("C", result) == false,
          "LL-11: C removed");
    CHECK(regressionList.search("D", result) == true,
          "LL-11: D exists");

    string regressionOutput = captureDisplay(regressionList);

    size_t regressionA = regressionOutput.find("Alpha");
    size_t regressionB = regressionOutput.find("Beta");
    size_t regressionD = regressionOutput.find("Delta");

    CHECK(regressionA != string::npos &&
          regressionB != string::npos &&
          regressionD != string::npos &&
          regressionA < regressionB &&
          regressionB < regressionD,
          "LL-11: Check final order");

    return testSummary();
}
