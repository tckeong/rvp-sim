#include "decode.h"

#include "instruction.h"

pipeline_result_t decode(machine_t *machine, clock_phase_t clock_phase) {
    pipeline_result_t id_result;

    if (clock_phase == CLOCK_FALLING_EDGE) {
        id_result = pregister_get_ID_EXE(&machine->cpu);
        return id_result;
    }

    pipeline_result_t if_result = pregister_get_IF_ID(&machine->cpu);
    u32               asm_instr = if_result.result;

    decoded_instruction_t dinstr = instruction_decode(asm_instr);
    dinstr.pc                    = if_result.dinstr.pc;

    id_result = (pipeline_result_t){.result = 0, .dinstr = dinstr, .state = PSTATE_RUN};

    pregister_set_ID_EXE(&machine->cpu, id_result);
    return id_result;
}
