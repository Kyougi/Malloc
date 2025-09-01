#include <stdio.h>
#include <stdlib.h>
#include "mymalloc.h"
#include "mymalloc.c"
#include <sys/time.h>
#include <time.h>


double task1() {
    int i,j;
    double totalTime = 0;
    clock_t start, end;

    for (i = 0; i < 50; i++) {
       start = clock(); // start timer for this iteration
        for (j = 0; j < 120; j++) {
       
        void *ptr = malloc(1);
        free(ptr);

        }

        end = clock(); //end timer for this iteration
        totalTime += (double)(end - start)/CLOCKS_PER_SEC;
    }

    return totalTime/50; 
}

double task2() {
    int i, j;
    void *ptrs[120];
    double totalTime = 0;
    clock_t start, end;

    for (i = 0; i < 50; i++) {
        start = clock(); // start timer for this iteration
        for (j = 0; j < 120; j++) {
            ptrs[j] = malloc(1);
        }
        for (j = 0; j < 120; j++) {
            free(ptrs[j]);
        }
        end = clock(); //end timer for this iteration
        totalTime += (double)(end - start) / CLOCKS_PER_SEC;
    }

    return totalTime / 50;
}

double task3() {
    void *ptrs[120] = { NULL }; 
    int allocations = 0; 
    int deallocations = 0; 
    int i, j;
    double totalTime = 0;
    clock_t start, end;

    //seed the random number generator with the current time
    srand(time(NULL));

    for (i = 0; i < 50; i++) {
        start = clock(); // start timer for this iteration
        while (allocations < 120) {
            //randomly choose whether to allocate or deallocate a 1-byte chunk
            if ((rand() % 2) == 0) {
                //allocate a 1-byte chunk and store the pointer in the array
                void *ptr = malloc(1);
                if (ptr != NULL) {
                    ptrs[allocations] = ptr;
                    allocations++;
                }
            } else {
                // deallocate a 1-byte chunk from the array (if there are any)
                if (allocations > deallocations) {
                    free(ptrs[deallocations]);
                    ptrs[deallocations] = NULL;
                    deallocations++;
                }
            }
        }

        //free any remaining allocated chunks
        while (deallocations < allocations) {
            free(ptrs[deallocations]);
            ptrs[deallocations] = NULL;
            deallocations++;
        }

        end = clock(); //end timer for this iteration
        totalTime += (double)(end - start) / CLOCKS_PER_SEC;
        allocations = 0;
        deallocations = 0;
        
        //reset array of pointers to NULL for next iteration
        for (j = 0; j < 120; j++) {
            ptrs[j] = NULL;
        }
    }

    return totalTime / 50;
}

//Stress Tests

//In task 4, it allocates the number of bytes based on the current 
//index (well position because you can't malloc 0 bytes) number up to 4098, 
//which is the size of the memory array. Then, immediatley free after allocating. 
//Performs the task 50 times.

//Mainly tests the coalescing process, in which resulted in fragmentation issues (should be explained in the ReadMe).
double task4() {
    int i, j;
    void *ptrs[4098];
    double totalTime = 0;
    clock_t start, end;

    for (i = 0; i < 50; i++) {
        start = clock(); //start timer for this iteration
        for (j = 0; j < 4098; j++) {
            ptrs[j] = malloc(j + 1);
            free(ptrs[j]);
        }
        end = clock(); //end timer for this iteration
        totalTime += (double)(end - start) / CLOCKS_PER_SEC;
    }

    return totalTime / 50;
}

//In task 5, we used a similar approach to task 3, but when deallocating a chunk, 
//we choose a random index between the number of allocations and 0, instead of always deallocating 
//the first chunk. We also replace the deallocated chunk with the last chunk in the 
//array, to avoid leaving gaps in the middle. The rest of the code is very similar to task 3.

//Also mainly tests the coalescing proces like in task 4.
double task5() {
    void *ptrs[120] = { NULL };
    int allocations = 0;
    int deallocations = 0;
    int i, j;
    double totalTime = 0;
    clock_t start, end;

    //seed the random number generator with the current time
    srand(time(NULL));

    for (i = 0; i < 50; i++) {
        start = clock();
        while (allocations < 120) {
            //randomly choose whether to allocate or deallocate a 1-byte chunk
            if ((rand() % 2) == 0) {
                //allocate a 1-byte chunk and store the pointer in the array
                void *ptr = malloc(1);
                if (ptr != NULL) {
                    ptrs[allocations] = ptr;
                    allocations++;
                }
            } else {
                // randomly deallocate a 1-byte chunk from the array (if there are any)
                if (allocations > 0) {
                    int index = rand() % allocations;
                    free(ptrs[index]);
                    ptrs[index] = ptrs[allocations - 1];
                    allocations--;
                }
            }
        }

        //free any remaining allocated chunks
        while (deallocations < allocations) {
            free(ptrs[deallocations]);
            ptrs[deallocations] = NULL;
            deallocations++;
        }

        end = clock(); //end timer for this iteration
        totalTime += (double)(end - start) / CLOCKS_PER_SEC;
        allocations = 0;
        deallocations = 0;

        //reset array of pointers to NULL for next iteration
        for (j = 0; j < 120; j++) {
            ptrs[j] = NULL;
        }
    }

    return totalTime / 50;
}


int main(int argc, char *argv[]) {
    double task1time = task1();
    double task2time = task2();
    double task3time = task3();
    double task4time = task4();
    double task5time = task5();

    printf("Task 1 average time: %f seconds\n", task1time);
    printf("Task 2 average time: %f seconds\n", task2time);
    printf("Task 3 average time: %f seconds\n", task3time);
    printf("Task 4 average time: %f seconds\n", task4time);
    printf("Task 5 average time: %f seconds\n", task5time);

    return 0;
    
}