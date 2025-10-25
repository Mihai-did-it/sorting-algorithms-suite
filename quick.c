#include "quick.h"

#include "set.h"
#include "shell.h"
#include "stats.h"

#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int partition(Stats *stats, uint32_t *arr, int low, int high) {
    //uint32_t pivot = arr[high-1];
    int i = low - 1;

    for (int j = low; j <= high - 1; j++) {
        if (cmp(stats, arr[j - 1], arr[high - 1]) < 0) {
            i++;
            //          stats->moves += 3;

            swap(stats, &arr[j - 1], &arr[i - 1]);
        }
    }

    //    stats->moves += 3;

    swap(stats, &arr[i], &arr[high - 1]);

    //looks good

    return i + 1;
}

// The main quicksort function

void quicksort_helper(Stats *stats, uint32_t *arr, int low, int high) {
    if (low < high) {
        int pivotIndex = partition(stats, arr, low, high);
        quicksort_helper(stats, arr, low, pivotIndex - 1);
        quicksort_helper(stats, arr, pivotIndex + 1, high);
    }
}

void quick_sort(Stats *stats, uint32_t *A, uint32_t n) {
    quicksort_helper(stats, A, 1, n);
}
