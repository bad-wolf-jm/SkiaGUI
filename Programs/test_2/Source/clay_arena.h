#pragma once

#include <cstdint>

// Clay_Arena is a memory arena structure that is used by clay to manage its internal allocations.
// Rather than creating it by hand, it's easier to use Clay_CreateArenaWithCapacityAndMemory()
typedef struct Clay_Arena
{
    uintptr_t nextAllocation;
    size_t    capacity;
    char     *memory;
} Clay_Arena;

// Creates an arena for clay to use for its internal allocations, given a certain capacity in bytes and a pointer to an allocation
// of at least that size. Intended to be used with Clay_MinMemorySize in the following way: uint32_t minMemoryRequired =
// Clay_MinMemorySize(); Clay_Arena clayMemory = Clay_CreateArenaWithCapacityAndMemory(minMemoryRequired,
// malloc(minMemoryRequired));
Clay_Arena Clay_CreateArenaWithCapacityAndMemory( size_t capacity, void *memory );
void      *Clay__Array_Allocate_Arena( int32_t capacity, uint32_t itemSize, Clay_Arena *arena );
