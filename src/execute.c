#include "execute.h"

#include "cpu.h"
#include "instruction.h"

pipeline_result_t execute(machine_t *machine, clock_phase_t clock_phase) {
    pipeline_result_t     decode_result = pregister_get_ID_EXE(&machine->cpu);
    decoded_instruction_t dinstr        = decode_result.dinstr;

    pipeline_result_t exe_result = {.dinstr = dinstr, .state = PSTATE_RUN};

    switch (dinstr.operation) {
        case ADD:
            break;
        case ADDI:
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

    pregister_set_ID_EXE(&machine->cpu, exe_result);
    return exe_result;
}
