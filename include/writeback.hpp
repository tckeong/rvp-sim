#ifndef WRITEBACK_H
#define WRITEBACK_H

#include "common.hpp"
#include "machine.hpp"
#include "pipeline_types.hpp"
#include "clock_phase.hpp"

PipelinePayload writeback(Machine *machine, ClockPhase clock_phase);

#endif /* WRITEBACK_H */
