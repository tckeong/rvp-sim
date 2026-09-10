#ifndef MACHINE_H
#define MACHINE_H

#include "types.h"

typedef enum { MSTATE_RUN, MSTATE_END } machine_state_t;

typedef struct {
    machine_state_t state;
    char            state_message[1024];
} machine_result_t;

machine_t        machine_init(void);
machine_result_t machine_run(machine_t *machine);

#endif /* MACHINE_H */
