#include "fetch.h"
#include "decode.h"
#include "execute.h"
#include "machine.h"

#include <assert.h>
#include <stdio.h>

u32 test_execute_instruction(machine_t *machine, u8 *data, size_t length) {
    machine_result_t mresult = machine_set_memory(machine, data, 0, length);
    if (mresult.state == MSTATE_END) {
        printf("Error happened while setting memory: %s\n", mresult.state_message);
        return -1;
    }

    pipeline_result_t presult;

    presult = fetch(machine, CLOCK_FALLING_EDGE);
    if (presult.state == PSTATE_FAULT) {
        char *error_message = cpu_error_message(machine->cpu.cpu_error);
        printf("Error happened while fetching: %s\n", error_message);

        return -1;
    }

    presult = decode(machine, CLOCK_RISING_EDGE);
    if (presult.state == PSTATE_FAULT) {
        char *error_message = cpu_error_message(machine->cpu.cpu_error);
        printf("Error happened while decoding: %s\n", error_message);

        return -1;
    }

    presult = decode(machine, CLOCK_FALLING_EDGE);
    if (presult.state == PSTATE_FAULT) {
        char *error_message = cpu_error_message(machine->cpu.cpu_error);
        printf("Error happened while decoding: %s\n", error_message);

        return -1;
    }

    presult = execute(machine, CLOCK_RISING_EDGE);
    if (presult.state == PSTATE_FAULT) {
        char *error_message = cpu_error_message(machine->cpu.cpu_error);
        printf("Error happened while decoding: %s\n", error_message);

        return -1;
    }

    presult = execute(machine, CLOCK_FALLING_EDGE);
    if (presult.state == PSTATE_FAULT) {
        char *error_message = cpu_error_message(machine->cpu.cpu_error);
        printf("Error happened while decoding: %s\n", error_message);

        return -1;
    }

    return presult.result;
}

int main(void) {
    printf("==================================================\n");
    printf("Test Execute:\n");

    machine_t machine = machine_init();
    u32       result_value;

    register_set_value(&machine.cpu, 1, 101);
    register_set_value(&machine.cpu, 2, 202);
    register_set_value(&machine.cpu, 3, 303);

    /* add x3, x1, x2 */
    u8 data1[]   = {0xB3, 0x81, 0x20, 0x00};
    result_value = test_execute_instruction(&machine, data1, sizeof(data1) / sizeof(u8));

    printf("The result value of data1: %d\n", result_value);
    assert(result_value == 303);

    /* addi x3, x1, 10 */
    u8 data2[] = {0x93, 0x81, 0xA0, 0x00};
    pc_set_value(&machine.cpu, 0);

    result_value = test_execute_instruction(&machine, data2, sizeof(data2) / sizeof(u8));

    printf("The result value of data2: %d\n", result_value);
    assert(result_value == 111);

    /* addi x3, x1, -10 */
    u8 data3[] = {0x93, 0x81, 0x60, 0xFF};
    pc_set_value(&machine.cpu, 0);

    result_value = test_execute_instruction(&machine, data3, sizeof(data3) / sizeof(u8));

    printf("The result value of data3: %d\n", result_value);
    assert(result_value == 91);

    /* lw x3, 4(x1)  */
    u8 data4[] = {0x83, 0xA1, 0x40, 0x00};
    pc_set_value(&machine.cpu, 0);

    result_value = test_execute_instruction(&machine, data4, sizeof(data4) / sizeof(u8));

    printf("The result value of data4: %d\n", result_value);
    assert(result_value == 105);

    /* sw x3, 4(x1) */
    u8 data5[] = {0x23, 0xA2, 0x30, 0x00};
    pc_set_value(&machine.cpu, 0);

    result_value = test_execute_instruction(&machine, data5, sizeof(data5) / sizeof(u8));

    printf("The result value of data5: %d\n", result_value);
    assert(result_value == 105);

    /* beq x1, x2, +8 */
    u8 data6[] = {0x63, 0x84, 0x20, 0x00};
    pc_set_value(&machine.cpu, 0);

    result_value = test_execute_instruction(&machine, data6, sizeof(data6) / sizeof(u8));

    printf("The result value of data6: %d\n", result_value);
    assert(result_value == 4);

    /* jal x1, +8 */
    u8 data7[] = {0xEF, 0x00, 0x80, 0x00};
    pc_set_value(&machine.cpu, 0);

    result_value = test_execute_instruction(&machine, data7, sizeof(data7) / sizeof(u8));

    printf("The result value of data7: %d\n", result_value);
    assert(result_value == 8);

    printf("==================================================\n\n");

    return 0;
}
