#include "memory.h"

memory_t memory_init() {
    memory_t memory;
    mem_init(memory.data, MEMORY_SIZE);

    return memory;
}

mem_result_t memory_get_data(memory_t *memory, u32 idx) {
    mem_result_t result;

    if (idx >= MEMORY_SIZE) {
        result = (mem_result_t){.access_result = MEM_ERROR, .data = 0};
        return result;
    }

    result = (mem_result_t){.access_result = MEM_FOUND, .data = memory->data[idx]};
    return result;
}

mem_result_t memory_set_data(memory_t *memory, u32 idx, u8 data) {
    mem_result_t result;

    if (idx >= MEMORY_SIZE) {
        result = (mem_result_t){.access_result = MEM_ERROR, .data = 0};
    }

    memory->data[idx] = data;

    result = (mem_result_t){.access_result = MEM_FOUND, .data = data};
    return result;
}
