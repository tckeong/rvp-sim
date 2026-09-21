#include "writeback.h"
#include "clock_phase.h"
#include "cpu.h"
#include "instruction.h"

pipeline_result_t writeback(machine_t *machine, clock_phase_t clock_phase) {
    pipeline_result_t wb_result;
    pipeline_result_t mem_result;

    if (clock_phase == CLOCK_RISING_EDGE) {
        mem_result = pregister_get_MEM(&machine->cpu, PREG_NEXT);
        pregister_set_WB(&machine->cpu, PREG_CURRENT, mem_result);

        wb_result = pregister_get_WB(&machine->cpu, PREG_NEXT);
        return wb_result;
    }

    mem_result = pregister_get_WB(&machine->cpu, PREG_CURRENT);

    switch (mem_result.dinstr.operation) {
        case ADD:
        case ADDI:
        case LW:
            register_set_value(&machine->cpu, mem_result.dinstr.rd, mem_result.result);
            break;
        case JAL:
            register_set_value(&machine->cpu, mem_result.dinstr.rd, mem_result.dinstr.pc + 4);
        default:
            break;
    }

    wb_result = mem_result;
    return wb_result;
}
