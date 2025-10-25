#include "batcher.h"
#include "set.h"
#include "stats.h"

#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
//#include "bubble.h"
#include "heap.h"
#include "quick.h"
#include "shell.h"

#define OPTIONS "asbqh r:n:p: H" //Options for the cases //Colons next to what needs to take input

int main(int argc, char **argv) {

    uint32_t seed = 13371453; //default seed here
    int opt = 0;
    char *seedptr;
    Set my_set = set_empty();
    uint32_t array_size = 100;
    uint32_t the_printer = 100;

    Stats stats;
    reset(&stats);

    while ((opt = getopt(argc, argv, OPTIONS)) != -1) {

        switch (opt) {

        case 'a': { //all sorts

            my_set = set_insert(my_set, 0);
            break;
        }

        case 's': { //shellsort

            my_set = set_insert(my_set, 1);

            break;
        }
        case 'b': //batcher sort
        {

            my_set = set_insert(my_set, 2);

            break;
        }

        case 'q': { //quicksort

            my_set = set_insert(my_set, 3);

            break;
        }

        case 'h': { //heap

            my_set = set_insert(my_set, 4);
            break;
        }

        case 'r': { //seed
            //SET LIMITS FOR THE SEED
            //
            //
            ///
            seed = strtoul(optarg, &seedptr, 10);

            break;
        }
        case 'n': { //size

            array_size = atoi(optarg);
            break;
        }
        case 'p': { //how many elements to be printed

            the_printer = atoi(optarg);

            //printf("%d",element_printer);

            break;
        }
        case 'H': { //how many elements to be printed

            //input_printer = atoi(optarg);
            printf("SYNOPSIS\n");
            printf("   A collection of comparison-based sorting algorithms.\n");
            printf("\n");
            printf("USAGE\n");
            printf("   ./sorting [-Hasbhq] [-n length] [-p elements] [-r seed]\n");
            printf("\n");
            printf("   -H              Display program help and usage.\n");
            printf("   -a              Enable all sorts.\n");
            printf("   -s              Enable Shell Sort.\n");
            printf("   -b              Enable Batcher Sort.\n");
            printf("   -h              Enable Heap Sort.\n");
            printf("   -q              Enable Quick Sort.\n");
            printf("   -n length       Specify number of array elements (default: 100).\n");
            printf("   -p elements     Specify number of elements to print (default: 100).\n");
            printf("   -r seed         Specify random seed (default: 13371453).\n");

            //printf("%d",element_printer);
            return 0;
            //break; //maybe remove this
        }
        default: { //size
            printf("SYNOPSIS\n");
            printf("   A collection of comparison-based sorting algorithms.\n");
            printf("\n");
            printf("USAGE\n");
            printf("   ./sorting [-Hasbhq] [-n length] [-p elements] [-r seed]\n");
            printf("\n");
            printf("   -H              Display program help and usage.\n");
            printf("   -a              Enable all sorts.\n");
            printf("   -s              Enable Shell Sort.\n");
            printf("   -b              Enable Batcher Sort.\n");
            printf("   -h              Enable Heap Sort.\n");
            printf("   -q              Enable Quick Sort.\n");
            printf("   -n length       Specify number of array elements (default: 100).\n");
            printf("   -p elements     Specify number of elements to print (default: 100).\n");
            printf("   -r seed         Specify random seed (default: 13371453).\n");

            return 1;
        }

            //ADD CASE FOR ? and make sure the ranges are made

            //ADD -H
        }
    } //end of while loop
    //set_member(Set s, int x);

    srandom(seed);

    if (set_member(my_set, 0) == 1) {

        /*
             my_set = set_insert(my_set,1);
	     my_set = set_insert(my_set,2);
             my_set = set_insert(my_set,3);
             my_set = set_insert(my_set,4);
           */

        //printf("shellsort");
        uint32_t *mainarr = (uint32_t *) calloc(
            array_size, sizeof(uint32_t)); //this allocates space and initializes to 0 using calloc

        for (uint32_t i = 0; i < array_size; i++) {

            int randy = random() & 0x3FFFFFFF; //this is the bitmasking
            mainarr[i] = randy;
        }

        uint32_t *shellarr = (uint32_t *) calloc(array_size, sizeof(uint32_t));

        for (uint32_t i = 0; i < array_size; i++) {

            shellarr[i] = mainarr[i];
        }

        shell_sort(&stats, shellarr, array_size);
        printf("Shell Sort, %d elements, %lu moves, %lu compares\n", array_size, stats.moves,
            stats.compares);

        if (the_printer > array_size) {
            the_printer = array_size;
        }
        for (uint32_t i = 0; i < the_printer; i++) {
            if (i % 5 == 0 && i != 0) {
                printf("\n");
            }
            printf("%13" PRIu32, shellarr[i]);

            if (i == the_printer - 1) {
                printf("\n");
            }
        }
        reset(&stats);
        free(shellarr);

        //printf("batcher Sort");

        uint32_t *batcherarr = (uint32_t *) calloc(
            array_size, sizeof(uint32_t)); //this allocates space and initializes to 0 using calloc

        for (uint32_t i = 0; i < array_size; i++) {

            batcherarr[i] = mainarr[i];
        }

        batcher_sort(&stats, batcherarr, array_size);
        printf("Batcher Sort, %d elements, %lu moves, %lu compares\n", array_size, stats.moves,
            stats.compares);

        if (the_printer > array_size) {
            the_printer = array_size;
        }

        for (uint32_t i = 0; i < the_printer; i++) {
            if (i % 5 == 0 && i != 0) {
                printf("\n");
            }
            printf("%13" PRIu32, batcherarr[i]);

            if (i == the_printer - 1) {
                printf("\n");
            }
        }
        reset(&stats);
        free(batcherarr);

        uint32_t *heaparr = (uint32_t *) calloc(
            array_size, sizeof(uint32_t)); //this allocates space and initializes to 0 using calloc

        for (uint32_t i = 0; i < array_size; i++) {

            //this is the bitmasking
            heaparr[i] = mainarr[i];
        }

        heap_sort(&stats, heaparr, array_size);
        printf("Heap Sort, %d elements, %lu moves, %lu compares\n", array_size, stats.moves,
            stats.compares);

        if (the_printer > array_size) {
            the_printer = array_size;
        }
        for (uint32_t i = 0; i < the_printer; i++) {
            if (i % 5 == 0 && i != 0) {
                printf("\n");
            }
            printf("%13" PRIu32, heaparr[i]);

            if (i == the_printer - 1) {
                printf("\n");
            }
        }
        reset(&stats);
        free(heaparr);

        uint32_t *quickarr = (uint32_t *) calloc(
            array_size, sizeof(uint32_t)); //this allocates space and initializes to 0 using calloc

        for (uint32_t i = 0; i < array_size; i++) {

            quickarr[i] = mainarr[i];
        }

        quick_sort(&stats, quickarr, array_size);
        printf("Quick Sort, %d elements, %lu moves, %lu compares\n", array_size, stats.moves,
            stats.compares);

        if (the_printer > array_size) {
            the_printer = array_size;
        }
        for (uint32_t i = 0; i < the_printer; i++) {
            if (i % 5 == 0 && i != 0) {
                printf("\n");
            }
            printf("%13" PRIu32, quickarr[i]);

            if (i == the_printer - 1) {
                printf("\n");
            }
        }
        reset(&stats);
        free(quickarr);

        free(mainarr);
    }

    if (set_member(my_set, 1) == 1) {
        //printf("shellsort");
        uint32_t *shellarr = (uint32_t *) calloc(
            array_size, sizeof(uint32_t)); //this allocates space and initializes to 0 using calloc

        for (uint32_t i = 0; i < array_size; i++) {

            int randy = random() & 0x3FFFFFFF; //this is the bitmasking
            shellarr[i] = randy;
        }

        shell_sort(&stats, shellarr, array_size);
        printf("Shell Sort, %d elements, %lu moves, %lu compares\n", array_size, stats.moves,
            stats.compares);

        if (the_printer > array_size) {
            the_printer = array_size;
        }
        for (uint32_t i = 0; i < the_printer; i++) {
            if (i % 5 == 0 && i != 0) {
                printf("\n");
            }
            printf("%13" PRIu32, shellarr[i]);

            if (i == the_printer - 1) {
                printf("\n");
            }
        }
        reset(&stats);
        free(shellarr);
    }

    if (set_member(my_set, 2) == 1) {

        //printf("batcher Sort");

        uint32_t *batcherarr = (uint32_t *) calloc(
            array_size, sizeof(uint32_t)); //this allocates space and initializes to 0 using calloc

        for (uint32_t i = 0; i < array_size; i++) {

            int randy = random() & 0x3FFFFFFF; //this is the bitmasking
            batcherarr[i] = randy;
        }

        batcher_sort(&stats, batcherarr, array_size);
        printf("Batcher Sort, %d elements, %lu moves, %lu compares\n", array_size, stats.moves,
            stats.compares);

        if (the_printer > array_size) {
            the_printer = array_size;
        }

        for (uint32_t i = 0; i < the_printer; i++) {
            if (i % 5 == 0 && i != 0) {
                printf("\n");
            }
            printf("%13" PRIu32, batcherarr[i]);

            if (i == the_printer - 1) {
                printf("\n");
            }
        }
        reset(&stats);
        free(batcherarr);
    }

    if (set_member(my_set, 3) == 1) {
        //printf("quicksort");

        uint32_t *quickarr = (uint32_t *) calloc(
            array_size, sizeof(uint32_t)); //this allocates space and initializes to 0 using calloc

        for (uint32_t i = 0; i < array_size; i++) {

            int randy = random() & 0x3FFFFFFF; //this is the bitmasking
            quickarr[i] = randy;
        }

        quick_sort(&stats, quickarr, array_size);
        printf("Quick Sort, %d elements, %lu moves, %lu compares\n", array_size, stats.moves,
            stats.compares);

        if (the_printer > array_size) {
            the_printer = array_size;
        }
        for (uint32_t i = 0; i < the_printer; i++) {
            if (i % 5 == 0 && i != 0) {
                printf("\n");
            }
            printf("%13" PRIu32, quickarr[i]);

            if (i == the_printer - 1) {
                printf("\n");
            }
        }
        reset(&stats);
        free(quickarr);
    }

    if (set_member(my_set, 4) == 1) { //heapsort
        //printf("heapsort");

        uint32_t *heaparr = (uint32_t *) calloc(
            array_size, sizeof(uint32_t)); //this allocates space and initializes to 0 using calloc

        for (uint32_t i = 0; i < array_size; i++) {

            int randy = random() & 0x3FFFFFFF; //this is the bitmasking
            heaparr[i] = randy;
        }

        heap_sort(&stats, heaparr, array_size);
        printf("Heap Sort, %d elements, %lu moves, %lu compares\n", array_size, stats.moves,
            stats.compares);

        if (the_printer > array_size) {
            the_printer = array_size;
        }
        for (uint32_t i = 0; i < the_printer; i++) {
            if (i % 5 == 0 && i != 0) {
                printf("\n");
            }
            printf("%13" PRIu32, heaparr[i]);

            if (i == the_printer - 1) {
                printf("\n");
            }
        }
        reset(&stats);
        free(heaparr);
    }

    return 0;
}
