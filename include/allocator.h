#ifndef ALLOCATOR_H
#define ALLOCATOR_H

#include <iostream>
#include <cstddef>

enum AllocationStrategy {
    FIRST_FIT,
    BEST_FIT
};

struct BlockHeader {
    size_t size;
    bool free;
    BlockHeader* next;
};

class MemoryAllocator {
private:
    char* memoryPool;
    size_t poolSize;
    BlockHeader* freeList;
    AllocationStrategy strategy;

public:
    MemoryAllocator(size_t size, AllocationStrategy strat);
    ~MemoryAllocator();

    void* allocate(size_t size);
    void deallocate(void* ptr);

    void printMemoryState();
    void coalesce();
};

#endif
