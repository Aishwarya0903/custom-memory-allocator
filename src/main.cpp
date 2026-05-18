#include "../include/allocator.h"

int main() {

    MemoryAllocator allocator(1024, FIRST_FIT);

    void* p1 = allocator.allocate(100);
    void* p2 = allocator.allocate(200);

    allocator.printMemoryState();

    allocator.deallocate(p1);

    allocator.printMemoryState();

    void* p3 = allocator.allocate(50);

    allocator.printMemoryState();

    allocator.deallocate(p2);
    allocator.deallocate(p3);

    allocator.printMemoryState();

    return 0;
}
