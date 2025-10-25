#include "batcher.h"

#include "set.h"
#include "stats.h"

#include <inttypes.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void comparator(Stats *stats, uint32_t A[], uint32_t x, uint32_t y) {

    if (cmp(stats, A[x], A[y]) > 0) {

        swap(stats, &A[x], &A[y]);
    }
}

uint32_t bit_len(uint32_t n) {

    uint32_t len = 0;

    while (n > 0) {
        n >>= 1;
        len++;
    }
    return len;
}

void batcher_sort(Stats *stats, uint32_t A[], uint32_t n) {
    if (n == 0) {
        return;
    }

    uint32_t t = bit_len(n); //floor(log2(n)) + 1;

    uint32_t p = 1 << (t - 1);

    while (p > 0) {
        uint32_t q = 1 << (t - 1);
        uint32_t r = 0;
        uint32_t d = p;

        while (d > 0) {
            uint32_t i;
            for (i = 0; i < n - d; ++i) {
                if ((i & p) == r) {
                    comparator(stats, A, i, i + d);
                }
            }
            d = q - p;
            q >>= 1;
            r = p;
        }
        p >>= 1;
    }
}
