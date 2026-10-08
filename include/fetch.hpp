#ifndef FETCH_H
#define FETCH_H

#include "common.hpp"
#include "machine.hpp"
#include "clock_phase.hpp"

PipelinePayload fetch(Machine *machine, ClockPhase clock_phase);

#endif /* FETCH_H */
