
#include "test_utils.h"
#include "../include/linkedlist.h"

#include <iostream>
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

int main() {
    cout << "=== linkedlist_tests ===\n\n";

    SupplierList list;
    Supplier result;

    // LL-01: Empty list
    CHECK(list.isEmpty() == true, "LL-01: Empty list");
    CHECK(list.size() == 0, "LL-01: Empty size");
    CHECK(list.search("SUP-01", result) == false, "LL-01: Search empty list");
    CHECK(list.remove("SUP-01") == false, "LL-01: Remove from empty list");

    cout << "LL-01 passed: Empty list\n";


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

    cout << "LL-02 passed: Insert and search\n";


    // LL-03: Duplicate ID
    Supplier duplicate = createSupplier(
        "SUP-01", "Mohamed", "01022222222"
    );

    CHECK(list.insert(duplicate) == false, "LL-03: Reject duplicate ID");
    CHECK(list.size() == 1, "LL-03: Size unchanged");

    cout << "LL-03 passed: Duplicate ID rejected\n";


    // LL-04: Search for missing supplier
    result.supplierID = "UNCHANGED";

    CHECK(list.search("SUP-99", result) == false, "LL-04: Search missing supplier");
    CHECK(result.supplierID == "UNCHANGED", "LL-04: Result unchanged");

    cout << "LL-04 passed: Search missing supplier\n";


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

    cout << "LL-05 passed: Remove head\n";


    // LL-06: Remove MIDDLE
    CHECK(list.remove("SUP-02") == true, "LL-06: Remove middle");
    CHECK(list.size() == 1, "LL-06: Check size");
    CHECK(list.search("SUP-02", result) == false, "LL-06: Middle removed");
    CHECK(list.search("SUP-03", result) == true, "LL-06: Remaining supplier exists");

    cout << "LL-06 passed: Remove middle\n";


    // LL-07: Remove TAIL
    CHECK(list.remove("SUP-03") == true, "LL-07: Remove tail");
    CHECK(list.size() == 0, "LL-07: Check size");
    CHECK(list.isEmpty() == true, "LL-07: List is empty");

    cout << "LL-07 passed: Remove tail\n";


    // LL-08: Insert and remove one supplier, then insert again
    Supplier s4 = createSupplier(
        "SUP-04", "Omar", "01055555555"
    );

    CHECK(list.insert(s4) == true, "LL-08: Insert supplier");
    CHECK(list.size() == 1, "LL-08: Check size");

    CHECK(list.remove("SUP-04") == true, "LL-08: Remove supplier");
    CHECK(list.size() == 0, "LL-08: Check empty size");
    CHECK(list.isEmpty() == true, "LL-08: List is empty");

    Supplier s5 = createSupplier(
        "SUP-05", "Nour", "01066666666"
    );

    CHECK(list.insert(s5) == true, "LL-08: Insert after removing all nodes");
    CHECK(list.size() == 1, "LL-08: Check size after reinsertion");

    CHECK(list.search("SUP-05", result) == true, "LL-08: Search reinserted supplier");

    cout << "LL-08 passed: Insert after removing all nodes\n";


    // LL-09: Remove from empty list
    CHECK(list.remove("SUP-99") == false, "LL-09: Remove missing supplier");

    cout << "LL-09 passed: Remove missing supplier\n";


    // LL-10: Display
    cout << "\nDisplaying suppliers:\n";

    list.display();


    cout << "\nAll Linked List tests passed successfully!\n";

    return 0;
}





