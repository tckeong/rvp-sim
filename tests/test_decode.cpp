#include "test_common.hpp"

int main(void)
{
    std::print("==================================================\n");
    std::print("Test Decode:\n");

    Machine machine;

    machine.cpu.set_register(1, 101);
    machine.cpu.set_register(2, 202);
    machine.cpu.set_register(3, 303);

    TestCommon test_common(&machine);
    test_common.set_test_functions({fetch, decode});

    /* add x3, x1, x2 */
    std::vector<u8> data1 = {0xB3, 0x81, 0x20, 0x00};

    if (test_common.set_memory(data1, 0).status == TestStatus::Failure) {
        return 1;
    }

    auto test_result = test_common.run_single_instruction();
    auto payload     = test_result.payload;

    assert(payload.instr.operation == Operation::ADD);
    assert(payload.instr.rd.idx == 3);
    assert(payload.instr.rs1.value == 101);
    assert(payload.instr.rs2.value == 202);

    /* addi x3, x1, 10 */
    std::vector<u8> data2 = {0x93, 0x81, 0xA0, 0x00};

    if (test_common.reset(data2, 0, 0).status == TestStatus::Failure) {
        return 1;
    }

    test_result = test_common.run_single_instruction();
    payload     = test_result.payload;

    assert(payload.instr.operation == Operation::ADDI);
    assert(payload.instr.rd.idx == 3);
    assert(payload.instr.rs1.value == 101);
    assert(payload.instr.imm == 10);

    /* lw x3, 4(x1)  */
    std::vector<u8> data3 = {0x83, 0xA1, 0x40, 0x00};

    if (test_common.reset(data3, 0, 0).status == TestStatus::Failure) {
        return 1;
    }

    test_result = test_common.run_single_instruction();
    payload     = test_result.payload;

    assert(payload.instr.operation == Operation::LW);
    assert(payload.instr.rd.idx == 3);
    assert(payload.instr.rs1.value == 101);
    assert(payload.instr.imm == 4);

    /* sw x3, 4(x1) */
    std::vector<u8> data4 = {0x23, 0xA2, 0x30, 0x00};

    if (test_common.reset(data4, 0, 0).status == TestStatus::Failure) {
        return 1;
    }

    test_result = test_common.run_single_instruction();
    payload     = test_result.payload;

    assert(payload.instr.operation == Operation::SW);
    assert(payload.instr.rs1.value == 101);
    assert(payload.instr.rs2.value == 303);
    assert(payload.instr.imm == 4);

    /* beq x1, x2, +8 */
    std::vector<u8> data5 = {0x63, 0x84, 0x20, 0x00};

    if (test_common.reset(data5, 0, 0).status == TestStatus::Failure) {
        return 1;
    }

    test_result = test_common.run_single_instruction();
    payload     = test_result.payload;

    assert(payload.instr.operation == Operation::BEQ);
    assert(payload.instr.rs1.value == 101);
    assert(payload.instr.rs2.value == 202);
    assert(payload.instr.imm == 8);

    /* jal x1, +8 */
    std::vector<u8> data6 = {0xEF, 0x00, 0x80, 0x00};

    if (test_common.reset(data6, 0, 0).status == TestStatus::Failure) {
        return 1;
    }

    test_result = test_common.run_single_instruction();
    payload     = test_result.payload;

    assert(payload.instr.operation == Operation::JAL);
    assert(payload.instr.rd.idx == 1);
    assert(payload.instr.imm == 8);

    /* eop */
    std::vector<u8> data7 = {0x00, 0x00, 0x00, 0xFF};

    if (test_common.reset(data7, 0, 0).status == TestStatus::Failure) {
        return 1;
    }

    test_result = test_common.run_single_instruction();
    payload     = test_result.payload;

    assert(payload.instr.operation == Operation::EOP);

    std::print("\nEnd of Test Decode\n");
    std::print("==================================================\n\n");

    return 0;
}
