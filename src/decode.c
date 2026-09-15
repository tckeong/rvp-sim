#include "decode.h"

#include "cpu.h"
#include "instruction.h"
#include "pipeline_types.h"

static void resolve_registers(machine_t *machine, decoded_instruction_t *dinstr) {
    operation_t operation = dinstr->operation;

    u32 rd_value;
    u32 rs1_value;
    u32 rs2_value;

    switch (operation) {
        case ADD:
            rs1_value = register_get_value(&machine->cpu, dinstr->rs1);
            rs2_value = register_get_value(&machine->cpu, dinstr->rs2);

            dinstr->rs1 = rs1_value;
            dinstr->rs2 = rs2_value;

            break;
        case ADDI:
            rs1_value   = register_get_value(&machine->cpu, dinstr->rs1);
            dinstr->rs1 = rs1_value;

            break;
        case LW:
            rs1_value   = register_get_value(&machine->cpu, dinstr->rs1);
            dinstr->rs1 = rs1_value;

            break;
        case SW:
            rs1_value = register_get_value(&machine->cpu, dinstr->rs1);
            rs2_value = register_get_value(&machine->cpu, dinstr->rs2);

            dinstr->rs1 = rs1_value;
            dinstr->rs2 = rs2_value;

            break;
        case BEQ:
            rs1_value = register_get_value(&machine->cpu, dinstr->rs1);
            rs2_value = register_get_value(&machine->cpu, dinstr->rs2);

            dinstr->rs1 = rs1_value;
            dinstr->rs2 = rs2_value;

            break;
        case JAL:
            break;
        default:
            /*
             * EOP
             * NOP
             */
            break;
    }
}

pipeline_result_t decode(machine_t *machine, clock_phase_t clock_phase) {
    static pipeline_result_t id_result;

    if (clock_phase == CLOCK_FALLING_EDGE) {
        id_result = pregister_get_ID_EXE(&machine->cpu);
        return id_result;
    }

    pipeline_result_t if_result = pregister_get_IF_ID(&machine->cpu);
    u32               asm_instr = if_result.result;

    decoded_instruction_t dinstr = instruction_decode(asm_instr);
    dinstr.pc                    = if_result.dinstr.pc;

    resolve_registers(machine, &dinstr);

    id_result = (pipeline_result_t){.result = 0, .dinstr = dinstr, .state = PSTATE_RUN};

    pregister_set_ID_EXE(&machine->cpu, id_result);
    return id_result;
}
