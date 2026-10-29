#include "cpu.hpp"
#include "machine.hpp"
#include "test_common.hpp"
#include "fetch.hpp"
#include "decode.hpp"
#include "execute.hpp"
#include "mem_access.hpp"
#include "memory.hpp"

#include <cassert>
#include <print>

int main(void)
{
    std::print("==================================================\n");
    std::print("Test MEM Access:\n");

    Machine machine;

    machine.cpu.set_register(1, 101);
    machine.cpu.set_register(2, 202);
    machine.cpu.set_register(3, 0x55545352);

    machine.memory.write_byte(105, 0x32);
    machine.memory.write_byte(106, 0x33);
    machine.memory.write_byte(107, 0x34);
    machine.memory.write_byte(108, 0x35);

    TestCommon<> test_common(&machine);
    test_common.set_test_functions({fetch, decode, execute, mem_access});

    /* lw x3, 4(x1)  */
    std::vector<u8> data1 = {0x83, 0xA1, 0x40, 0x00};

    if (test_common.set_memory(data1, 0).status == TestStatus::Failure) {
        return 1;
    }

    auto test_result = test_common.run();
    auto payload     = test_result.payload;

    std::print("The result value of data1: 0x{}\n", payload.value);
    assert(payload.value == 0x35343332);

    /* sw x3, 4(x2) */
    std::vector<u8> data2 = {0x23, 0x22, 0x31, 0x00};

    if (test_common.reset_memory(data2, 0, 0).status == TestStatus::Failure) {
        return 1;
    }

    test_result = test_common.run();
    payload     = test_result.payload;

    std::print("The result value of data2: 0x{:x}\n", payload.value);
    assert(machine.memory.read_byte(206).data == 0x52);
    assert(machine.memory.read_byte(207).data == 0x53);
    assert(machine.memory.read_byte(208).data == 0x54);
    assert(machine.memory.read_byte(209).data == 0x55);

    /* beq x1, x2, +8 */
    std::vector<u8> data3 = {0x63, 0x84, 0x20, 0x00};

    if (test_common.reset_memory(data3, 0, 0).status == TestStatus::Failure) {
        return 1;
    }

    machine.cpu.set_register(1, 505);
    machine.cpu.set_register(2, 505);

    test_result = test_common.run();
    payload     = test_result.payload;

    std::print("The result value of data3: {}\n", payload.value);
    assert(payload.value == 8);
    /*
     * After branch taken, pc = 8, and the next instruction is at address 8
     * In the next cycle falling edge, pc will fetch and update to 12
     */
    assert(machine.cpu.get_pc() == 12);

    /* jal x1, +8 */
    std::vector<u8> data4 = {0xEF, 0x00, 0x80, 0x00};

    if (test_common.reset_memory(data4, 12, 12).status == TestStatus::Failure) {
        return 1;
    }

    test_result = test_common.run();
    payload     = test_result.payload;

    std::print("The result value of data4: {}\n", payload.value);
    assert(payload.value == 20);

    /* jal x1, -8 */
    std::vector<u8> data5 = {0xEF, 0xF0, 0x9F, 0xFF};

    if (test_common.reset_memory(data5, 20, 20).status == TestStatus::Failure) {
        return 1;
    }

    test_result = test_common.run();
    payload     = test_result.payload;

    std::print("The result value of data5: {}\n", payload.value);
    assert(payload.value == 12);

    std::print("\nEnd of Test MEM Access\n");
    std::print("==================================================\n\n");

    return 0;
}
