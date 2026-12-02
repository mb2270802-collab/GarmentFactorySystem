// =====================================================================
//  sorting.h  -  Course algorithm: MERGE SORT (approved decision)
//  OWNER: Wadaa Mahmoud (Merge Sort)  Branch: feature/stack-sorting
//
//  Kept SEPARATE from InvoiceManager (approved). InvoiceManager only calls
//  mergeSortByRemaining() on the array it gets from InvoiceBST::toArray().
//
//  WHY MERGE SORT (for the report, official R6 "explain the choice"):
//   - O(n log n) in EVERY case (best, average, worst); no bad input order.
//   - STABLE: invoices with the same remaining balance keep their order.
//     toArray() returns them sorted by ID, so ties stay in ID order.
//   - The BST already gives fast search by ID, so a sorting algorithm adds
//     something new: ranking invoices by money still owed.
//   Cost: O(n) extra memory for the temporary array used while merging.
//
//  RULES FOR THE OWNER:
//   - Implement it by hand (divide, sort halves recursively, merge).
//   - No std::sort / std::stable_sort / std::vector / any library sort.
//   - Temporary memory with new[] / delete[] only; no leaks.
//   - You may add private helpers as 'static' functions in sorting.cpp.
// =====================================================================
#ifndef SORTING_H
#define SORTING_H

#include "models.h"

// Sorts arr[0 .. n-1] IN PLACE by remainingAmount, LARGEST first
// (descending). Stable: equal balances keep their original relative order.
// n <= 1 -> nothing to do (must not crash for n == 0).
// Complexity: time O(n log n), extra space O(n).
void mergeSortByRemaining(Invoice arr[], int n);

#endif // SORTING_H
