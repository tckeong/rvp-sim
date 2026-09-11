#ifndef MEMORY_H
#define MEMORY_H

#include "common.h"

/* 1 MiB */
#define MEMORY_SIZE 1024 * 1024

typedef struct {
    u8 data[MEMORY_SIZE];
} memory_t;

typedef enum { MEM_FOUND, MEM_ERROR } mem_access_t;
typedef struct {
    mem_access_t access_result;
    u8           data;
} mem_result_t;

memory_t memory_init();

mem_result_t memory_get_data(memory_t *memory, u32 idx);
mem_result_t memory_set_data(memory_t *memory, u32 idx, u8 data);

#endif /* MEMORY_H */
