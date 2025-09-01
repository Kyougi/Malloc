#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mymalloc.h"

#define MEMSIZE 4096

static char memory[MEMSIZE];

typedef struct metadata{
    int free; 
    size_t size;
    struct metadata *next; 
} Metadata;

//Function to find free block 
static Metadata *findFree(size_t size) {
  Metadata *curr = (Metadata *)memory;
  while (curr) {
    if (curr -> free && curr -> size >= size) {
      return curr;
    }
    curr = curr -> next;
  }
  return NULL;
}
//Function to split a block
static Metadata *split(Metadata *ptr, size_t size) {
  if (ptr -> size - size > sizeof(Metadata)) {

    Metadata *new = (Metadata *)((char *)(ptr + 1) + size);
    new -> size = ptr -> size - size - sizeof(Metadata);
    new -> next = ptr -> next;
    new -> free = 1;
    ptr -> size = size;
    ptr -> next = new;
  }
  ptr -> free = 0;
  return ptr;
}

void *mymalloc(size_t size, char *file, int line) {
  if (size <= 0) { 
    printf("Error: invalid size provided.\n");
    return NULL; 
  }

  Metadata *ptr = findFree(size); // Tries to find a free block for the requested size

  //If no free block was found
  if (!ptr) {

    //traverse metadata to find the last block
    Metadata *last = (Metadata *)memory;
    while (last -> next) {
      last = last -> next;
    }

    //Check if memory array has enough space for the requested size
    if ((char *)(last + 1) + last -> size + sizeof(Metadata) >= memory + MEMSIZE) {
      printf("Error: not enough memory for size.\n");
      return NULL;
    }

    //Allocate new block
    ptr = (Metadata *)((char *)(last + 1) + last -> size);
    ptr -> size = size;
    ptr -> next = NULL;
    ptr -> free = 0;
    last -> next = ptr;
  } else {
    ptr = split(ptr, size); //Splits the block if it's larger than the requested size
  }

  //Check that the allocated block doesn't overlap with any other allocated blocks
  Metadata *curr = (Metadata *)memory;
  while (curr) {
    if ((void *)(curr + 1) < (void *)(ptr + 1) && (void *)((char *)(curr + 1) + curr->size) > (void *)(ptr + 1)) {
      printf("Error: allocated block overlaps with another block at line %d in %s.\n", line, file);
      return NULL;
    }
    curr = curr->next;
  }

  return (void *)(ptr + 1); //Returns a pointer to the allocated memory
}

//Function to merge two adjacent free blocks
static Metadata *merge(Metadata *prev, Metadata *ptr) {
  prev -> size += sizeof(Metadata) + ptr -> size;
  prev -> next = ptr -> next;
  return prev;
}

void myfree(void *ptr, char *file, int line) {
  if (!ptr) {
    printf("Error: null pointer provided to myfree() at line %d in %s.\n", line, file);
    return;
  }

  //Pointer to the metadata for this block
  Metadata *ptrblock = (Metadata*)ptr - 1;

  //Check if the pointer is within the memory array
  if (ptrblock < (Metadata*)memory || ptrblock >= (Metadata*)(memory + MEMSIZE)) {
    printf("Error: pointer provided to myfree() is outside of memory range at line %d in %s.\n", line, file);
    return;
  }

  //Err.c case 3: Check if the block is already free
  if (ptrblock -> free) {
    printf("Error: block is already freed at line %d in %s.\n", line, file);
    return;
  }

  //Err.c case 2: Check if the pointer is at the start of a chunk/block
  if (ptr != (void *)(ptrblock + 1)) {
    printf("Error: pointer provided to myfree() is not at the start of a block at line %d in %s.\n", line, file);
    return;
  }

  //Err.c case 1: Error check if the provided pointer was obtained from mymalloc()
  Metadata *curr = (Metadata *)memory;
  while (curr) {
    if ((void *)(curr + 1) == ptr) {
      break;
    }
    curr = curr -> next;
  }

  if (!curr) {
    printf("Error: pointer provided to myfree() was not obtained from mymalloc() at line %d in %s.\n", line, file);
    return;
  }

  //Mark the block as free
  ptrblock -> free = 1;

  //Fixed merging to account for fragmentation:
  //Merge adjacent free blocks both before and after the block being freed
  curr = (Metadata*)memory;
  while (curr) {
    if (curr -> free && curr -> next && curr -> next -> free) {
      //Merge curr and curr->next
      curr = merge(curr, curr -> next);
    } else {
      curr = curr -> next;
    }
  }

  //Merge any free blocks before the block being freed
  curr = (Metadata*)memory;
  while (curr && curr -> next != ptrblock) {
    if (curr -> free && curr -> next && curr -> next -> free) {
      //Merge curr and curr->next
      curr = merge(curr, curr -> next);
    } else {
      curr = curr -> next;
    }
  }

  //Merge any free blocks after the block being freed
  curr = ptrblock;
  while (curr && curr -> next) {
    if (curr -> free && curr -> next -> free) {
      //Merge curr and curr->next
      curr = merge(curr, curr -> next);
    } else {
      curr = curr -> next;
    }
  }
}