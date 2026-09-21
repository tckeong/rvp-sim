#include "decode.h"

#include "cpu.h"
#include "instruction.h"
#include "pipeline_types.h"

static u32 resolve_sign_extend(u32 value, u8 bits) {
    u32 sign = 1 << (bits - 1);
    return (value ^ sign) - sign;
}

static void resolve_values(machine_t *machine, decoded_instruction_t *dinstr) {
    operation_t operation = dinstr->operation;

    u32 rd_value;
    u32 rs1_value;
    u32 rs2_value;
    u32 imm_value;

    switch (operation) {
        case ADD:
            rs1_value = register_get_value(&machine->cpu, dinstr->rs1);
            rs2_value = register_get_value(&machine->cpu, dinstr->rs2);

            dinstr->rs1 = rs1_value;
            dinstr->rs2 = rs2_value;

            break;
        case ADDI:
            rs1_value = register_get_value(&machine->cpu, dinstr->rs1);
            imm_value = resolve_sign_extend(dinstr->imm, 12);

            dinstr->rs1 = rs1_value;
            dinstr->imm = imm_value;

            break;
        case LW:
            rs1_value = register_get_value(&machine->cpu, dinstr->rs1);
            imm_value = resolve_sign_extend(dinstr->imm, 12);

            dinstr->rs1 = rs1_value;
            dinstr->imm = imm_value;

            break;
        case SW:
            rs1_value = register_get_value(&machine->cpu, dinstr->rs1);
            rs2_value = register_get_value(&machine->cpu, dinstr->rs2);
            imm_value = resolve_sign_extend(dinstr->imm, 12);

            dinstr->rs1 = rs1_value;
            dinstr->rs2 = rs2_value;
            dinstr->imm = imm_value;

            break;
        case BEQ:
            rs1_value = register_get_value(&machine->cpu, dinstr->rs1);
            rs2_value = register_get_value(&machine->cpu, dinstr->rs2);
            imm_value = resolve_sign_extend(dinstr->imm, 13);

            dinstr->rs1 = rs1_value;
            dinstr->rs2 = rs2_value;
            dinstr->imm = imm_value;

            break;
        case JAL:
            imm_value   = resolve_sign_extend(dinstr->imm, 21);
            dinstr->imm = imm_value;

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
    pipeline_result_t id_result;
    pipeline_result_t if_result;

    if (clock_phase == CLOCK_RISING_EDGE) {
        if_result = pregister_get_IF(&machine->cpu, PREG_NEXT);
        pregister_set_ID(&machine->cpu, PREG_CURRENT, if_result);

        id_result = pregister_get_ID(&machine->cpu, PREG_NEXT);
        return id_result;
    }

    if_result     = pregister_get_ID(&machine->cpu, PREG_CURRENT);
    u32 asm_instr = if_result.result;

    decoded_instruction_t dinstr = instruction_decode(asm_instr);
    dinstr.pc                    = if_result.dinstr.pc;

    resolve_values(machine, &dinstr);

    id_result = (pipeline_result_t){.result = 0, .dinstr = dinstr, .state = PSTATE_RUN};

    pregister_set_ID(&machine->cpu, PREG_NEXT, id_result);
    return id_result;
}
