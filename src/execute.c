#include "execute.h"

#include "clock_phase.h"
#include "cpu.h"
#include "instruction.h"
#include "pipeline_types.h"

pipeline_result_t execute(machine_t *machine, clock_phase_t clock_phase) {
    pipeline_result_t exe_result;
    pipeline_result_t id_result;

    if (clock_phase == CLOCK_RISING_EDGE) {
        id_result = pregister_get_ID(&machine->cpu, PREG_NEXT);
        pregister_set_EXE(&machine->cpu, PREG_CURRENT, id_result);

        exe_result = pregister_get_EXE(&machine->cpu, PREG_NEXT);
        return exe_result;
    }

    id_result                    = pregister_get_EXE(&machine->cpu, PREG_CURRENT);
    decoded_instruction_t dinstr = id_result.dinstr;

    exe_result = (pipeline_result_t){.dinstr = dinstr, .state = PSTATE_RUN};

    switch (dinstr.operation) {
        case ADD:
            exe_result.result = dinstr.rs1 + dinstr.rs2;

            break;
        case ADDI:
            exe_result.result = dinstr.rs1 + dinstr.imm;

            break;
        case LW:
            exe_result.result = dinstr.rs1 + dinstr.imm;

            break;
        case SW:
            exe_result.result = dinstr.rs1 + dinstr.imm;

            break;
        case BEQ:
            u32 diff          = dinstr.rs1 - dinstr.rs2;
            exe_result.result = (diff == 0) ? dinstr.pc + dinstr.imm : dinstr.pc + 4;

            break;
        case JAL:
            exe_result.result = dinstr.pc + dinstr.imm;

            break;
        default:
            break;
    }

    pregister_set_EXE(&machine->cpu, PREG_NEXT, exe_result);
    return exe_result;
}
