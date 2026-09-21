#include "clock_phase.h"
#include "cpu.h"
#include "machine.h"

#include "fetch.h"
#include "decode.h"
#include "execute.h"
#include "mem_access.h"
#include "memory.h"

#include <assert.h>
#include <stdio.h>

u32 test_mem_access_instruction(machine_t *machine, u32 start_addr, u8 *data, size_t length) {
    machine_result_t mresult = machine_set_memory(machine, data, start_addr, length);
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

    presult = mem_access(machine, CLOCK_RISING_EDGE);
    if (presult.state == PSTATE_FAULT) {
        char *error_message = cpu_error_message(machine->cpu.cpu_error);
        printf("Error happened while decoding: %s\n", error_message);

        return -1;
    }

    presult = mem_access(machine, CLOCK_FALLING_EDGE);
    if (presult.state == PSTATE_FAULT) {
        char *error_message = cpu_error_message(machine->cpu.cpu_error);
        printf("Error happened while decoding: %s\n", error_message);

        return -1;
    }

    return presult.result;
}

int main(void) {
    printf("==================================================\n");
    printf("Test MEM Access:\n");

    machine_t machine = machine_init();
    u32       result_value;

    register_set_value(&machine.cpu, 1, 101);
    register_set_value(&machine.cpu, 2, 202);
    register_set_value(&machine.cpu, 3, 0x55545352);

    memory_set_data(&machine.memory, 105, 0x32);
    memory_set_data(&machine.memory, 106, 0x33);
    memory_set_data(&machine.memory, 107, 0x34);
    memory_set_data(&machine.memory, 108, 0x35);

    /* lw x3, 4(x1)  */
    u8 data1[] = {0x83, 0xA1, 0x40, 0x00};
    pc_set_value(&machine.cpu, 0);

    result_value = test_mem_access_instruction(&machine, 0, data1, sizeof(data1) / sizeof(u8));

    printf("The result value of data1: 0x%x\n", result_value);
    assert(result_value == 0x35343332);

    /* sw x3, 4(x2) */
    u8 data2[] = {0x23, 0x22, 0x31, 0x00};
    pc_set_value(&machine.cpu, 0);

    result_value = test_mem_access_instruction(&machine, 0, data2, sizeof(data2) / sizeof(u8));

    printf("The result value of data2: 0x%x\n", result_value);
    assert(memory_get_data(&machine.memory, 206).data == 0x52);
    assert(memory_get_data(&machine.memory, 207).data == 0x53);
    assert(memory_get_data(&machine.memory, 208).data == 0x54);
    assert(memory_get_data(&machine.memory, 209).data == 0x55);

    /* beq x1, x2, +8 */
    u8 data3[] = {0x63, 0x84, 0x20, 0x00};

    pc_set_value(&machine.cpu, 0);
    register_set_value(&machine.cpu, 1, 505);
    register_set_value(&machine.cpu, 2, 505);

    result_value = test_mem_access_instruction(&machine, 0, data3, sizeof(data3) / sizeof(u8));

    printf("The result value of data3: %d\n", result_value);
    assert(result_value == 8);
    assert(machine.cpu.pc == 8);

    /* jal x1, +8 */
    u8 data4[] = {0xEF, 0x00, 0x80, 0x00};
    pc_set_value(&machine.cpu, 12);

    result_value = test_mem_access_instruction(&machine, 12, data4, sizeof(data4) / sizeof(u8));

    printf("The result value of data4: %d\n", result_value);
    assert(result_value == 20);

    /* jal x1, -8 */
    u8 data5[] = {0xEF, 0xF0, 0x9F, 0xFF};

    result_value = test_mem_access_instruction(&machine, 20, data5, sizeof(data5) / sizeof(u8));

    printf("The result value of data5: %d\n", result_value);
    assert(result_value == 12);

    printf("==================================================\n\n");

    return 0;
}
