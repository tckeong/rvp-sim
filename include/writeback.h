#ifndef WRITEBACK_H
#define WRITEBACK_H

#include "common.h"
#include "types.h"

pipeline_result_t writeback(machine_t *machine, clock_phase_t clock_phase,
                            pipeline_result_t prev_presult);

#endif /* WRITEBACK_H */
