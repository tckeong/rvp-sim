#ifndef FUNCTIONAL_H
#define FUNCTIONAL_H

#include "common.hpp"
#include "cpu_error.hpp"
#include "machine.hpp"

/*
 * Functional reference engine: runs one whole instruction per step, with no
 * pipeline timing. It shares the decoder (Instruction) and the calculation
 * (compute) with the pipeline, but never touches the pipeline registers.
 *
 * A step either completes the instruction or changes nothing: on a fault,
 * registers, memory and the PC keep their old values.
 */

enum class StepStatus {
    Retired, /* instruction completed */
    Ended,   /* EOP reached; it is not executed or counted */
    Fault,   /* instruction at pc faulted; see error */
    Limit    /* functional_run hit max_instructions */
};

struct StepResult {
    StepStatus status;
    u32        pc; /* address of the instruction responsible */
    CpuError   error;
};

StepResult functional_step(Machine *machine);

/* step until EOP, a fault, or max_instructions completed instructions */
StepResult functional_run(Machine *machine, u64 max_instructions);

#endif /* FUNCTIONAL_H */
