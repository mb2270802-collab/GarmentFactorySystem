#include "../include/sorting.h"

static void merge(Invoice arr[], Invoice temp[], int left, int mid, int right) {
    int i = left, j = mid, k = left;
    while (i < mid && j < right) {
        double diff = arr[j].remainingAmount - arr[i].remainingAmount;
        if (diff > MONEY_EPS) temp[k++] = arr[j++];
        else                  temp[k++] = arr[i++];
    }
    while (i < mid)   temp[k++] = arr[i++];
    while (j < right) temp[k++] = arr[j++];
    for (int p = left; p < right; ++p) arr[p] = temp[p];
}

static void mergeSortHelper(Invoice arr[], Invoice temp[], int left, int right) {
    if (right - left <= 1) return;
    int mid = left + (right - left) / 2;
    mergeSortHelper(arr, temp, left, mid);
    mergeSortHelper(arr, temp, mid, right);
    merge(arr, temp, left, mid, right);
}

void mergeSortByRemaining(Invoice arr[], int n) {
    if (arr == nullptr || n <= 1) return;
    Invoice* temp = new Invoice[n];
    try {
        mergeSortHelper(arr, temp, 0, n);
    } catch (...) {
        delete[] temp;
        throw;
    }
    delete[] temp;
}
