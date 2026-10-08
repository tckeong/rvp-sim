#ifndef MEM_ACCESS_H
#define MEM_ACCESS_H

#include "common.hpp"
#include "pipeline_types.hpp"
#include "machine.hpp"
#include "clock_phase.hpp"

PipelinePayload mem_access(Machine *machine, ClockPhase clock_phase);

#endif /* MEM_ACCESS_H */
