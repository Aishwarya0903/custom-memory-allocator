#include "../include/allocator.h"
#include <vector>
#include <cstdlib>
#include <ctime>

int main() {

    srand(time(0));

    MemoryAllocator allocator(1024 * 1024, BEST_FIT);

    std::vector<void*> allocations;

    for (int i = 0; i < 1000; i++) {

        size_t size = rand() % 256 + 1;

        void* ptr = allocator.allocate(size);

        if (ptr) {
            allocations.push_back(ptr);
        }

        if (rand() % 2 && !allocations.empty()) {

            int index = rand() % allocations.size();

            allocator.deallocate(allocations[index]);

            allocations.erase(allocations.begin() + index);
        }
    }

    allocator.printMemoryState();

    return 0;
}
