#include <iostream>
#include <cstddef>
#include <cstdlib>
#include <new>
#include <stdexcept>

class FixedPool {
private:
    static constexpr std::size_t BLOCK_SIZE = 16;

    struct Block {
        union {
            Block* next; 
            alignas(std::max_align_t) char data[BLOCK_SIZE];
        };
    };

    Block* pool_ptr = nullptr;
    Block* free_list_head = nullptr;
    std::size_t total_blocks = 0;

public:
    explicit FixedPool(std::size_t count) : total_blocks(count) {
        if (total_blocks == 0) {
            return;
        }
        pool_ptr = static_cast<Block*>(
            ::operator new(sizeof(Block) * total_blocks, std::align_val_t(alignof(Block)))
        );

        for (std::size_t i = 0; i < total_blocks - 1; ++i) {
            pool_ptr[i].next = &pool_ptr[i + 1];
        }
        pool_ptr[total_blocks - 1].next = nullptr;

        free_list_head = &pool_ptr[0];
    }

    void* allocate() {
        if (!free_list_head) {
            return nullptr;
        }

        Block* block = free_list_head;
        free_list_head = block->next;

        return static_cast<void*>(block->data);
    }

    void deallocate(void* ptr) {
        if (!ptr) return;
        Block* block = reinterpret_cast<Block*>(
            static_cast<char*>(ptr) - offsetof(Block, data)
        );

        block->next = free_list_head;
        free_list_head = block;
    }

    ~FixedPool() {
        if (pool_ptr) {
            ::operator delete(pool_ptr, std::align_val_t(alignof(Block)));
        }
    }

    FixedPool(const FixedPool&) = delete;
    FixedPool& operator=(const FixedPool&) = delete;
};