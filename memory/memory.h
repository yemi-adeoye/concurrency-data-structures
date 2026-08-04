//
// Created by supa on 8/3/26.
//

#ifndef CONCURRENCY_101_MEMORY_H
#define CONCURRENCY_101_MEMORY_H
#include <stddef.h>

typedef struct Allocation {
     size_t size;
     char *file;
     int line;
     char *address;
}Allocation;

typedef struct {
     size_t allocations;
     size_t frees;
     size_t allocated_bytes;
     size_t freed_bytes;
}Memory;

void *cc_malloc(size_t size);
#endif //CONCURRENCY_101_MEMORY_H
