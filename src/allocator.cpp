#include "../include/allocator.h"

MemoryAllocator::MemoryAllocator(size_t size, AllocationStrategy strat) {
    poolSize = size;
    strategy = strat;

    memoryPool = new char[poolSize];

    freeList = (BlockHeader*)memoryPool;
    freeList->size = poolSize - sizeof(BlockHeader);
    freeList->free = true;
    freeList->next = nullptr;
}

MemoryAllocator::~MemoryAllocator() {
    delete[] memoryPool;
}

void* MemoryAllocator::allocate(size_t size) {
    BlockHeader* current = freeList;
    BlockHeader* bestBlock = nullptr;

    while (current) {
        if (current->free && current->size >= size) {

            if (strategy == FIRST_FIT) {
                bestBlock = current;
                break;
            }

            if (strategy == BEST_FIT) {
                if (!bestBlock || current->size < bestBlock->size) {
                    bestBlock = current;
                }
            }
        }

        current = current->next;
    }

    if (!bestBlock) {
        return nullptr;
    }

    if (bestBlock->size > size + sizeof(BlockHeader)) {

        BlockHeader* newBlock =
            (BlockHeader*)((char*)bestBlock +
            sizeof(BlockHeader) + size);

        newBlock->size =
            bestBlock->size - size - sizeof(BlockHeader);

        newBlock->free = true;
        newBlock->next = bestBlock->next;

        bestBlock->next = newBlock;
        bestBlock->size = size;
    }

    bestBlock->free = false;

    return (char*)bestBlock + sizeof(BlockHeader);
}

void MemoryAllocator::deallocate(void* ptr) {

    if (!ptr) return;

    BlockHeader* block =
        (BlockHeader*)((char*)ptr - sizeof(BlockHeader));

    block->free = true;

    coalesce();
}

void MemoryAllocator::coalesce() {

    BlockHeader* current = freeList;

    while (current && current->next) {

        if (current->free && current->next->free) {

            current->size +=
                sizeof(BlockHeader) +
                current->next->size;

            current->next = current->next->next;
        }
        else {
            current = current->next;
        }
    }
}

void MemoryAllocator::printMemoryState() {

    BlockHeader* current = freeList;

    std::cout << "\nMemory State:\n";

    while (current) {

        std::cout
            << "Block Size: "
            << current->size
            << " | Free: "
            << current->free
            << "\n";

        current = current->next;
    }
}
