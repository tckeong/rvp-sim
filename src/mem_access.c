#include "mem_access.h"
#include "clock_phase.h"
#include "common.h"
#include "cpu.h"
#include "cpu_error.h"
#include "instruction.h"
#include "memory.h"
#include "pipeline_types.h"

pipeline_result_t mem_access(machine_t *machine, clock_phase_t clock_phase) {
    pipeline_result_t mem_result;
    pipeline_result_t exe_result;

    if (clock_phase == CLOCK_RISING_EDGE) {
        exe_result = pregister_get_EXE(&machine->cpu, PREG_NEXT);
        pregister_set_MEM(&machine->cpu, PREG_CURRENT, exe_result);

        if (instruction_is_branch(exe_result.dinstr)) {
            pc_set_value(&machine->cpu, exe_result.result);
        }

        mem_result = pregister_get_MEM(&machine->cpu, PREG_NEXT);
        return mem_result;
    }

    exe_result = pregister_get_MEM(&machine->cpu, PREG_CURRENT);
    if (!instruction_is_mem_access(exe_result.dinstr)) {
        mem_result = exe_result;
        pregister_set_MEM(&machine->cpu, PREG_NEXT, mem_result);

        return mem_result;
    }

    mem_result = (pipeline_result_t){.dinstr = exe_result.dinstr, .result = 0, .state = PSTATE_RUN};

    mem_result_t result_byte1;
    mem_result_t result_byte2;
    mem_result_t result_byte3;
    mem_result_t result_byte4;
    mem_result_t result_byte5;
    mem_result_t result_byte6;
    mem_result_t result_byte7;
    mem_result_t result_byte8;

    u32 value;

    u8 byte1;
    u8 byte2;
    u8 byte3;
    u8 byte4;
    u8 byte5;
    u8 byte6;
    u8 byte7;
    u8 byte8;

    switch (exe_result.dinstr.operation) {
        case SW:
            value = exe_result.dinstr.rs2;

            byte1 = value & 0xFF;
            byte2 = (value >> 8) & 0xFF;
            byte3 = (value >> 16) & 0xFF;
            byte4 = (value >> 24) & 0xFF;

            result_byte1 = memory_set_data(&machine->memory, exe_result.result, byte1);
            result_byte2 = memory_set_data(&machine->memory, exe_result.result + 1, byte2);
            result_byte3 = memory_set_data(&machine->memory, exe_result.result + 2, byte3);
            result_byte4 = memory_set_data(&machine->memory, exe_result.result + 3, byte4);

            if (result_byte1.access_result == MEM_ERROR ||
                result_byte2.access_result == MEM_ERROR ||
                result_byte3.access_result == MEM_ERROR ||
                result_byte4.access_result == MEM_ERROR) {
                cpu_error_set(&machine->cpu, INVALID_MEM_ACCESS);
                mem_result.state = PSTATE_FAULT;

                return mem_result;
            }

            mem_result.result = value;
            break;
        case LW:
            result_byte1 = memory_get_data(&machine->memory, exe_result.result);
            result_byte2 = memory_get_data(&machine->memory, exe_result.result + 1);
            result_byte3 = memory_get_data(&machine->memory, exe_result.result + 2);
            result_byte4 = memory_get_data(&machine->memory, exe_result.result + 3);

            if (result_byte1.access_result == MEM_ERROR ||
                result_byte2.access_result == MEM_ERROR ||
                result_byte3.access_result == MEM_ERROR ||
                result_byte4.access_result == MEM_ERROR) {
                cpu_error_set(&machine->cpu, INVALID_MEM_ACCESS);
                mem_result.state = PSTATE_FAULT;

                return mem_result;
            }

            byte1 = result_byte1.data;
            byte2 = result_byte2.data;
            byte3 = result_byte3.data;
            byte4 = result_byte4.data;

            u32 value         = le2v(byte1, byte2, byte3, byte4);
            mem_result.result = value;

            break;
        default:
            break;
    }

    pregister_set_MEM(&machine->cpu, PREG_NEXT, mem_result);
    return mem_result;
}
