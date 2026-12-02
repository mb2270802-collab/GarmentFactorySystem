// sorting.cpp - Merge Sort by remainingAmount, LARGEST first, stable.
#include "../include/sorting.h"

// Merges sorted arr[lo..mid-1] and arr[mid..hi-1] using tmp (same size as arr).
// On a tie (difference below MONEY_EPS) the element from the LEFT half is taken first.
static void mergeHalves(Invoice arr[], Invoice tmp[], int lo, int mid, int hi) {
    int i = lo, j = mid, k = lo;
    while (i < mid && j < hi) {
        double diff = arr[j].remainingAmount - arr[i].remainingAmount;
        if (diff > MONEY_EPS) tmp[k++] = arr[j++];   // right is strictly larger
        else                  tmp[k++] = arr[i++];   // left larger or tie
    }
    while (i < mid) tmp[k++] = arr[i++];
    while (j < hi)  tmp[k++] = arr[j++];
    for (int p = lo; p < hi; ++p) arr[p] = tmp[p];
}

static void sortRange(Invoice arr[], Invoice tmp[], int lo, int hi) {
    if (hi - lo <= 1) return;
    int mid = lo + (hi - lo) / 2;
    sortRange(arr, tmp, lo, mid);
    sortRange(arr, tmp, mid, hi);
    mergeHalves(arr, tmp, lo, mid, hi);
}

void mergeSortByRemaining(Invoice arr[], int n) {
    if (arr == nullptr || n <= 1) return;
    Invoice* tmp = new Invoice[n];
    sortRange(arr, tmp, 0, n);
    delete[] tmp;
}
