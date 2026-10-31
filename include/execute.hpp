#ifndef EXECUTE_H
#define EXECUTE_H

#include "common.hpp"
#include "machine.hpp"
#include "clock_phase.hpp"

/*
 * Pure calculation shared by the EX stage and the functional engine:
 * ALU result (ADD, ADDI), effective address (LW, SW), or next PC (BEQ, JAL).
 * Returns 0 for operations with no calculation (EOP, NOP).
 */
u32 compute(const Instruction &instr, u32 rs1, u32 rs2);

PipelinePayload execute(Machine *machine, ClockPhase clock_phase);

#endif /* EXECUTE_H */
