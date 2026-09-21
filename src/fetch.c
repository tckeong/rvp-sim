#include "fetch.h"

#include "cpu.h"
#include "instruction.h"
#include "memory.h"
#include "cpu_error.h"
#include "pipeline_types.h"

/*
 * CLOCK_RISING_EDGE: do nothing
 * CLOCK_FALLING_EDGE: fetch the instruction
 * 
 * For branching, it modify pc in CLOCK_RISING_EDGE
 * Hence waiting in CLOCK_RISING_EDGE, and do the 
 * actual instruction reading in CLOCK_FALLING_EDGE
 */
pipeline_result_t fetch(machine_t *machine, clock_phase_t clock_phase) {
    static pipeline_result_t if_result;

    if (clock_phase == CLOCK_RISING_EDGE) {
        if_result = pregister_get_IF(&machine->cpu, PREG_NEXT);
        return if_result;
    }

    u32 asm_instr_addr = pc_get_value(&machine->cpu);

    mem_result_t result_byte1 = memory_get_data(&machine->memory, asm_instr_addr);
    mem_result_t result_byte2 = memory_get_data(&machine->memory, asm_instr_addr + 1);
    mem_result_t result_byte3 = memory_get_data(&machine->memory, asm_instr_addr + 2);
    mem_result_t result_byte4 = memory_get_data(&machine->memory, asm_instr_addr + 3);

    if (result_byte1.access_result == MEM_ERROR || result_byte2.access_result == MEM_ERROR ||
        result_byte3.access_result == MEM_ERROR || result_byte4.access_result == MEM_ERROR) {
        cpu_error_set(&machine->cpu, INVALID_MEM_ACCESS);
        if_result =
            (pipeline_result_t){.result = 0, .dinstr = dinstr_default_value, .state = PSTATE_FAULT};

        return if_result;
    }

    u8 byte1 = result_byte1.data;
    u8 byte2 = result_byte2.data;
    u8 byte3 = result_byte3.data;
    u8 byte4 = result_byte4.data;

    u32 asm_instr = le2v(byte1, byte2, byte3, byte4);

    if_result = (pipeline_result_t){
        .result = asm_instr, .dinstr = dinstr_default_value, .state = PSTATE_RUN};
    if_result.dinstr.pc = pc_get_value(&machine->cpu);

    pc_increase(&machine->cpu);
    pregister_set_IF(&machine->cpu, PREG_NEXT, if_result);

    return if_result;
}
