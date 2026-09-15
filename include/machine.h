#ifndef MACHINE_H
#define MACHINE_H

#include "types.h"

typedef enum { MSTATE_RUN, MSTATE_END } machine_state_t;

typedef struct {
    machine_state_t state;
    char            state_message[1024];
} machine_result_t;

machine_t        machine_init(void);
machine_result_t machine_set_memory(machine_t *machine, u8 *data, u32 start_addr, u32 length);
machine_result_t machine_run(machine_t *machine);

#endif /* MACHINE_H */
