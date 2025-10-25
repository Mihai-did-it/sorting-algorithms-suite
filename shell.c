
#include "gaps.h"
#include "set.h"
#include "stats.h"

#include <inttypes.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/*
int next_gap(uint32_t n){

        if (n==2)
        {
            return 1;
        }
        else if(n<2){
            return 0;
        }
        else{
            return (5*n)/11;
        }

}

*/

void shell_sort(Stats *stats, uint32_t *arr, uint32_t n_elements) {

    /// possibly need to calculate the first gap BEFORE
    //Stats stats;
    for (uint32_t k = 0; k < GAPS; k++) {

        uint32_t gap = gaps[k];

        for (uint32_t i = gap; i < n_elements; i++) {

            uint32_t j = i;

            uint32_t temp = arr[i];
            stats->moves += 1;

            while (j >= gap && cmp(stats, temp, arr[j - gap]) == -1) {
                arr[j] = arr[j - gap];
                stats->moves += 1; //two moves
                j -= gap;
            }
            arr[j] = temp;
            stats->moves += 1;
        }
    }
}

/* 
    for (uint32_t gap = next_gap(n_elements); gap > 0; gap = next_gap(gap)){

        for (uint32_t i = gap; i<n_elements; i++ ){

            for(uint32_t k = i; k>gap-1;k=k-gap){
                if(cmp(stats, arr[k],arr[k-gap])<0){
                    swap(stats,&arr[k],&arr[k-1]);
                }
            }
        }
    }
*/

//}   //end of shell_sort

///////
///////
// TESTING FUNC MAIN()
//
//

/*
 *
int main(){
    uint32_t arr[10] = {5, 4, 1, 8, 7, 6, 3, 2, 9, 0};
    uint32_t n_elements = 10;
    Stats stats = {0,0};

    printf("Unsorted Array: \n");
    for (uint32_t i = 0; i < n_elements; i++){
        printf("%d ", arr[i]);
    }
    printf("\n");

    shell_sort(&stats, arr, n_elements);

    printf("Sorted Array: \n");
    for (uint32_t i = 0; i < n_elements; i++){
        printf("%d ", arr[i]);
    }
    printf("\n");

    printf("Number of Comparisons: %" PRIu64 "\n", stats.compares);
    printf("Number of Moves: %" PRIu64 "\n", stats.moves);

    return 0;
}

*/
