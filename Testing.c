#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mymalloc.h"
#include "mymalloc.c"


void test1() {
    // Test malloc() reserves unallocated memory
    void* p = malloc(100);
    if (p == NULL) {
        printf("test1 failed: malloc returned NULL\n");
        exit(1);
    }
    free(p);
    printf("test1 passed\n");
}

void test2() {
    // Test malloc() returns a pointer to an object that does not overlap with any other allocated object
    void* p1 = malloc(100);
    void* p2 = malloc(100);
    if ((p1 + 100 > p2 && p2 + 100 > p1) || (p1 >= p2 && p1 < p2 + 100) || (p2 >= p1 && p2 < p1 + 100)) {
    printf("test2 failed: allocated objects overlap\n");
    exit(1);
}
    free(p1);
    free(p2);
    printf("test2 passed\n");
}

void test3() {
    // Test that allocated objects do not overlap after being filled with distinct byte patterns
    int num_objects = 10;
    int object_size = 100;
    void* objects[num_objects];
    char patterns[num_objects];
    for (int i = 0; i < num_objects; i++) {
        objects[i] = malloc(object_size);
        if (objects[i] == NULL) {
            printf("test3 failed: malloc returned NULL\n");
            exit(1);
        }
        memset(objects[i], i + 1, object_size);
        patterns[i] = i + 1;
    }
    for (int i = 0; i < num_objects; i++) {
        for (int j = 0; j < object_size; j++) {
            if (*((char*)objects[i] + j) != patterns[i]) {
                printf("test3 failed: object %d does not contain expected pattern\n", i);
                exit(1);
            }
        }
    }
    for (int i = 0; i < num_objects; i++) {
        free(objects[i]);
    }
    printf("test3 passed\n");
}

int main() {
//Error Testing
//Calling free() with an address not obtained from malloc().
int x;
free(&x);

//Calling free() with an address not at the start of a chunk.
int *p = malloc(sizeof(int)*2);
free(p + 1);

//Calling free() a second time on the same pointer.
int *r = malloc(sizeof(int)*100);
int *q = r;
free(r);
free(q);

int *ptr = malloc(0);

test1();
test2();
test3();
printf("All tests passed\n");
return 0;

}