#include "machine.h"

#include <string.h>

#include "cpu_error.h"
#include "pipeline.h"

machine_t machine_init(void) {
    machine_t machine = {.cpu = cpu_init(), .memory = memory_init()};
    return machine;
}

machine_result_t machine_run(machine_t *machine) {
    machine_result_t result = {
        .state = MSTATE_END,
    };

    pipeline_result_t pipeline_result;
    while (1) {
        pipeline_result = pipeline_tick(machine);

        if (pipeline_result.state == PSTATE_FAULT || pipeline_result.state == PSTATE_END) {
            break;
        }
    }

    char *message = get_cpu_error_message(machine->cpu.cpu_error);
    strncpy(result.state_message, message, 1024);

    return result;
}
