#ifndef MEMORY_H
#define MEMORY_H

#include "common.h"

/* 1 MiB */
#define MEMORY_SIZE 1024 * 1024

typedef struct {
    u8 data[MEMORY_SIZE];
} memory_t;

memory_t memory_init();

#endif /* MEMORY_H */
