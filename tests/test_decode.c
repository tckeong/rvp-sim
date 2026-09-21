#include "cpu.h"
#include "decode.h"

#include "fetch.h"
#include "instruction.h"
#include "machine.h"
#include "pipeline_types.h"
#include "types.h"

#include <assert.h>
#include <stdio.h>

decoded_instruction_t test_decode_instruction(char *test_title, machine_t *machine, u8 *data,
                                              size_t length) {

    machine_result_t mresult = machine_set_memory(machine, data, 0, length);
    if (mresult.state == MSTATE_END) {
        printf("Error happened while setting memory: %s\n", mresult.state_message);
        return ws(decoded_instruction_t);
    }

    pipeline_result_t presult;

    presult = fetch(machine, CLOCK_FALLING_EDGE);
    if (presult.state == PSTATE_FAULT) {
        char *error_message = cpu_error_message(machine->cpu.cpu_error);
        printf("Error happened while fetching: %s\n", error_message);

        return ws(decoded_instruction_t);
    }

    presult = decode(machine, CLOCK_RISING_EDGE);
    if (presult.state == PSTATE_FAULT) {
        char *error_message = cpu_error_message(machine->cpu.cpu_error);
        printf("Error happened while decoding: %s\n", error_message);

        return ws(decoded_instruction_t);
    }

    presult = decode(machine, CLOCK_FALLING_EDGE);
    if (presult.state == PSTATE_FAULT) {
        char *error_message = cpu_error_message(machine->cpu.cpu_error);
        printf("Error happened while decoding: %s\n", error_message);

        return ws(decoded_instruction_t);
    }

    decoded_instruction_t dinstr = presult.dinstr;
    printf("%s: Decode successful: operation: %s, rd: %d, rs1: %d, rs2: %d, imm: %d, pc: 0x%x\n",
           test_title, instruction_operation_str(dinstr.operation), dinstr.rd, dinstr.rs1,
           dinstr.rs2, dinstr.imm, dinstr.pc);

    return dinstr;
}

int main(void) {
    printf("==================================================\n");
    printf("Test Decode:\n");

    decoded_instruction_t dinstr;
    machine_t             machine = machine_init();

    register_set_value(&machine.cpu, 1, 101);
    register_set_value(&machine.cpu, 2, 202);
    register_set_value(&machine.cpu, 3, 303);

    /* add x3, x1, x2 */
    u8 data1[] = {0xB3, 0x81, 0x20, 0x00};

    dinstr = test_decode_instruction("Test ADD", &machine, data1, sizeof(data1) / sizeof(u8));

    assert(dinstr.operation == ADD);
    assert(dinstr.rd == 3);
    assert(dinstr.rs1 == 101);
    assert(dinstr.rs2 == 202);

    /* addi x3, x1, 10 */
    u8 data2[] = {0x93, 0x81, 0xA0, 0x00};
    pc_set_value(&machine.cpu, 0);

    dinstr = test_decode_instruction("Test ADDI", &machine, data2, sizeof(data2) / sizeof(u8));

    assert(dinstr.operation == ADDI);
    assert(dinstr.rd == 3);
    assert(dinstr.rs1 == 101);
    assert(dinstr.imm == 10);

    /* lw x3, 4(x1)  */
    u8 data3[] = {0x83, 0xA1, 0x40, 0x00};
    pc_set_value(&machine.cpu, 0);

    dinstr = test_decode_instruction("Test LW", &machine, data3, sizeof(data3) / sizeof(u8));

    assert(dinstr.operation == LW);
    assert(dinstr.rd == 3);
    assert(dinstr.rs1 == 101);
    assert(dinstr.imm == 4);

    /* sw x3, 4(x1) */
    u8 data4[] = {0x23, 0xA2, 0x30, 0x00};
    pc_set_value(&machine.cpu, 0);

    dinstr = test_decode_instruction("Test SW", &machine, data4, sizeof(data4) / sizeof(u8));

    assert(dinstr.operation == SW);
    assert(dinstr.rs1 == 101);
    assert(dinstr.rs2 == 303);
    assert(dinstr.imm == 4);

    /* beq x1, x2, +8 */
    u8 data5[] = {0x63, 0x84, 0x20, 0x00};
    pc_set_value(&machine.cpu, 0);

    dinstr = test_decode_instruction("Test BEQ", &machine, data5, sizeof(data5) / sizeof(u8));

    assert(dinstr.operation == BEQ);
    assert(dinstr.rs1 == 101);
    assert(dinstr.rs2 == 202);
    assert(dinstr.imm == 8);

    /* jal x1, +8 */
    u8 data6[] = {0xEF, 0x00, 0x80, 0x00};
    pc_set_value(&machine.cpu, 0);

    dinstr = test_decode_instruction("Test JAL", &machine, data6, sizeof(data6) / sizeof(u8));

    assert(dinstr.operation == JAL);
    assert(dinstr.rd == 1);
    assert(dinstr.imm == 8);

    printf("==================================================\n\n");

    return 0;
}
