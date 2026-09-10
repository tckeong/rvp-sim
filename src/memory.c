#include "memory.h"

memory_t memory_init() {
    memory_t memory;
    mem_init(memory.data, MEMORY_SIZE);

    return memory;
}
