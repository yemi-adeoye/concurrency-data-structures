#include <stddef.h>

#include "memory.h"

#include <stdlib.h>

Memory memory;

void *cc_malloc(const size_t size) {
    void *pointer_to_memory = malloc(size);
    if (pointer_to_memory != NULL) {
        memory.allocated_bytes += size;
        memory.allocations += 1;
        return pointer_to_memory;
    }

    return NULL;
}
