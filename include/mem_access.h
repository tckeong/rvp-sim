#ifndef MEM_ACCESS_H
#define MEM_ACCESS_H

#include "common.h"
#include "types.h"

pipeline_result_t mem_access(machine_t *machine, clock_phase_t clock_phase,
                             pipeline_result_t prev_presult);

#endif /* MEM_ACCESS_H */
