#include "execute.h"

#include "cpu.h"
#include "instruction.h"

pipeline_state_t execute(machine_t *machine, clock_phase_t clock_phase) {
    pipeline_state_t  pstate;
    pipeline_result_t decode_result = get_ID_EXE_pregister(&machine->cpu);
    operation_t       operation     = decode_result.operation;

    pipeline_result_t exe_result = {.operation = operation, .state = PSTATE_RUN};

    switch (operation.instruction) {
        case ADD:
        case ADDI:
            exe_result.result = operation.operand_2 + operation.operand_3;
            break;
        case LW:
            break;
        case SW:
            break;
        case BEQ:
            break;
        case JAL:
            break;
        default:
            break;
    }

    set_ID_EXE_pregister(&machine->cpu, exe_result);
    return exe_result.state;
}
