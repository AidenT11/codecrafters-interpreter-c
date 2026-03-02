#ifndef clox_memory_h
#define clox_memory_h

#include "common.h"
#include "object.h"

void *reallocate(void *pointer, size_t ol_size, size_t new_size);

#define ALLOCATE(type, count) \
    (type*)reallocate(NULL, 0, sizeof(type) * count)

#define FREE(type, pointer) reallocate(pointer, sizeof(type), 0)

#endif