#include <assert.h>
#include <stdio.h>

#include "cpu_error.h"
#include "machine.h"
#include "fetch.h"
#include "pipeline_types.h"
#include "types.h"

int main(void) {
    printf("==================================================\n");
    printf("Test Fetch:\n");

    u8 data[] = {0xB3, 0x81, 0x20, 0x00, 0xB2, 0x82, 0x21, 0x00};

    machine_t        machine = machine_init();
    machine_result_t mresult = machine_set_memory(&machine, data, 0, sizeof(data) / sizeof(u8));

    if (mresult.state == MSTATE_END) {
        printf("Error happened while setting memory: %s\n", mresult.state_message);
        return 1;
    }

    pipeline_result_t presult;
    presult = fetch(&machine, CLOCK_FALLING_EDGE);

    if (presult.state == PSTATE_FAULT) {
        char *error_message = cpu_error_message(machine.cpu.cpu_error);
        printf("Error happened while fetching: %s\n", error_message);

        return 1;
    }

    printf("Fetch successfully: 0x%x\n", presult.result);
    assert(presult.result == 0x002081B3);

    presult = fetch(&machine, CLOCK_FALLING_EDGE);

    if (presult.state == PSTATE_FAULT) {
        char *error_message = cpu_error_message(machine.cpu.cpu_error);
        printf("Error happened while fetching: %s\n", error_message);

        return 1;
    }

    printf("Fetch successfully: 0x%x\n", presult.result);
    assert(presult.result == 0x002182B2);

    printf("==================================================\n\n");

    return 0;
}
