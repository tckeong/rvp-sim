#ifndef WRITEBACK_H
#define WRITEBACK_H

#include "common.h"
#include "types.h"
#include "pipeline_types.h"
#include "clock_phase.h"

pipeline_result_t writeback(machine_t *machine, clock_phase_t clock_phase);

#endif /* WRITEBACK_H */
