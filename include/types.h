#ifndef TYPES_H
#define TYPES_H

#include "cpu.h"
#include "memory.h"

/* wildcard struct */
#define ws(t) (t){0}

typedef enum { CLOCK_RISING_EDGE, CLOCK_FALLING_EDGE } clock_phase_t;

typedef struct {
    cpu_t    cpu;
    memory_t memory;
} machine_t;

#endif /* TYPES_H */
