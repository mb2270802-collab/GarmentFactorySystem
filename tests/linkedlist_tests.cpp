
#include "test_utils.h"
#include "../include/linkedlist.h"

#include <iostream>
#include <cassert>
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
    assert(list.isEmpty() == true);
    assert(list.size() == 0);

    assert(list.search("SUP-01", result) == false);
    assert(list.remove("SUP-01") == false);

    cout << "LL-01 passed: Empty list\n";


    // LL-02: Insert one supplier
    Supplier s1 = createSupplier(
        "SUP-01", "Ahmed", "01011111111"
    );

    assert(list.insert(s1) == true);
    assert(list.size() == 1);
    assert(list.isEmpty() == false);

    assert(list.search("SUP-01", result) == true);
    assert(result.supplierID == "SUP-01");
    assert(result.name == "Ahmed");
    assert(result.phone == "01011111111");

    cout << "LL-02 passed: Insert and search\n";


    // LL-03: Duplicate ID
    Supplier duplicate = createSupplier(
        "SUP-01", "Mohamed", "01022222222"
    );

    assert(list.insert(duplicate) == false);
    assert(list.size() == 1);

    cout << "LL-03 passed: Duplicate ID rejected\n";


    // LL-04: Search for missing supplier
    result.supplierID = "UNCHANGED";

    assert(list.search("SUP-99", result) == false);
    assert(result.supplierID == "UNCHANGED");

    cout << "LL-04 passed: Search missing supplier\n";


    // Insert second supplier
    Supplier s2 = createSupplier(
        "SUP-02", "Mariam", "01033333333"
    );

    assert(list.insert(s2) == true);
    assert(list.size() == 2);


    // Insert third supplier
    Supplier s3 = createSupplier(
        "SUP-03", "Sara", "01044444444"
    );

    assert(list.insert(s3) == true);
    assert(list.size() == 3);


    // LL-05: Remove HEAD
    assert(list.remove("SUP-01") == true);
    assert(list.size() == 2);

    assert(list.search("SUP-01", result) == false);
    assert(list.search("SUP-02", result) == true);
    assert(list.search("SUP-03", result) == true);

    cout << "LL-05 passed: Remove head\n";


    // LL-06: Remove MIDDLE
    assert(list.remove("SUP-02") == true);
    assert(list.size() == 1);

    assert(list.search("SUP-02", result) == false);
    assert(list.search("SUP-03", result) == true);

    cout << "LL-06 passed: Remove middle\n";


    // LL-07: Remove TAIL
    assert(list.remove("SUP-03") == true);
    assert(list.size() == 0);
    assert(list.isEmpty() == true);

    cout << "LL-07 passed: Remove tail\n";


    // LL-08: Insert and remove one supplier, then insert again
    Supplier s4 = createSupplier(
        "SUP-04", "Omar", "01055555555"
    );

    assert(list.insert(s4) == true);
    assert(list.size() == 1);

    assert(list.remove("SUP-04") == true);
    assert(list.size() == 0);
    assert(list.isEmpty() == true);

    Supplier s5 = createSupplier(
        "SUP-05", "Nour", "01066666666"
    );

    assert(list.insert(s5) == true);
    assert(list.size() == 1);

    assert(list.search("SUP-05", result) == true);

    cout << "LL-08 passed: Insert after removing all nodes\n";


    // LL-09: Remove from empty list
    assert(list.remove("SUP-99") == false);

    cout << "LL-09 passed: Remove missing supplier\n";


    // LL-10: Display
    cout << "\nDisplaying suppliers:\n";

    list.display();


    cout << "\nAll Linked List tests passed successfully!\n";

    return 0;
}




