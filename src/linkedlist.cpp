// linkedlist.cpp  -  STUB created by Team Leader so the project compiles.
// TODO(Dmianah - SupplierList): replace every function body with the real
// implementation. Keep the signatures exactly as in linkedlist.h.
#include "../include/linkedlist.h"

SupplierList::SupplierList() : head(nullptr), count(0) {}

SupplierList::~SupplierList() {
    // TODO: delete all nodes
    head = nullptr;
    count = 0;
}

bool SupplierList::insert(const Supplier& s) {
    (void)s; // TODO: reject duplicate ID, append at end
    return false;
}

bool SupplierList::remove(const string& supplierID) {
    (void)supplierID; // TODO: handle head / middle / tail
    return false;
}

bool SupplierList::search(const string& supplierID, Supplier& result) const {
    (void)supplierID; (void)result; // TODO
    return false;
}

void SupplierList::display() const {
    std::cout << "[STUB] SupplierList::display() not implemented yet.\n";
}

int SupplierList::size() const { return 0; }        // TODO: return count

bool SupplierList::isEmpty() const { return true; } // TODO
