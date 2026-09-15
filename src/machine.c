#include "machine.h"

#include <string.h>

#include "cpu_error.h"
#include "memory.h"
#include "pipeline.h"

machine_t machine_init(void) {
    machine_t machine = {.cpu = cpu_init(), .memory = memory_init()};
    return machine;
}

machine_result_t machine_set_memory(machine_t *machine, u8 *data, u32 start_addr, u32 length) {
    machine_result_t result = {.state = MSTATE_RUN};
    mem_result_t     mresult;

    for (u32 i = 0; i < length; i++) {
        mresult = memory_set_data(&machine->memory, start_addr + i, data[i]);

        if (mresult.access_result == MEM_ERROR) {
            result = (machine_result_t){
                .state = MSTATE_END,
            };
        }
    }

    char *message = cpu_error_message(machine->cpu.cpu_error);
    strncpy(result.state_message, message, 1024 - 1);

    return result;
}

machine_result_t machine_run(machine_t *machine) {
    machine_result_t result = {
        .state = MSTATE_END,
    };

    pipeline_result_t pipeline_result;
    while (1) {
        pipeline_result = pipeline_tick(machine);

        if (pipeline_result.state != PSTATE_RUN) {
            break;
        }
    }

    char *message = cpu_error_message(machine->cpu.cpu_error);
    strncpy(result.state_message, message, 1024 - 1);

    return result;
}
