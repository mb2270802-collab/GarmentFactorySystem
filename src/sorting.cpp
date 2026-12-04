
#include "../include/sorting.h"

static void merge(Invoice arr[], Invoice temp[], int left, int mid, int right) {
    int i = left;
    int j = mid;
    int k = left;

    while (i < mid && j < right) {
        if (arr[j].remainingAmount - arr[i].remainingAmount > MONEY_EPS) {
            temp[k] = arr[j];
            j++;
        } else {
            temp[k] = arr[i];
            i++;
        }
        k++;
    }

    while (i < mid) {
        temp[k] = arr[i];
        i++;
        k++;
    }

    while (j < right) {
        temp[k] = arr[j];
        j++;
        k++;
    }

    for (int p = left; p < right; p++) {
        arr[p] = temp[p];
    }
}

static void mergeSort(Invoice arr[], Invoice temp[], int left, int right) {
    if (right - left <= 1) {
        return;
    }

    int mid = left + (right - left) / 2;

    mergeSort(arr, temp, left, mid);
    mergeSort(arr, temp, mid, right);
    merge(arr, temp, left, mid, right);
}

void mergeSortByRemaining(Invoice arr[], int n) {
    if (arr == nullptr || n <= 1) {
        return;
    }

    Invoice* temp = new Invoice[n];

    try {
        mergeSort(arr, temp, 0, n);
    } catch (...) {
        delete[] temp;
        throw;
    }

    delete[] temp;
}
