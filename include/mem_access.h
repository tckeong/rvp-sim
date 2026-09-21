#ifndef MEM_ACCESS_H
#define MEM_ACCESS_H

#include "common.h"
#include "pipeline_types.h"
#include "types.h"
#include "clock_phase.h"

pipeline_result_t mem_access(machine_t *machine, clock_phase_t clock_phase);

#endif /* MEM_ACCESS_H */
