#ifndef DECODE_H
#define DECODE_H

#include "common.hpp"
#include "machine.hpp"
#include "clock_phase.hpp"

PipelinePayload decode(Machine *machine, ClockPhase clock_phase);

#endif /* DECODE_H */
