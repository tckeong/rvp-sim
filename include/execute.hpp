#ifndef EXECUTE_H
#define EXECUTE_H

#include "common.hpp"
#include "machine.hpp"
#include "clock_phase.hpp"

PipelinePayload execute(Machine *machine, ClockPhase clock_phase);

#endif /* EXECUTE_H */
