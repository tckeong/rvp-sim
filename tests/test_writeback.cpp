#include "cpu.hpp"
#include "machine.hpp"
#include "test_common.hpp"
#include "fetch.hpp"
#include "decode.hpp"
#include "execute.hpp"
#include "mem_access.hpp"
#include "writeback.hpp"

#include <print>
#include <cassert>

int main(void)
{
    printf("==================================================\n");
    printf("Test Writeback:\n");

    Machine machine;

    machine.cpu.set_register(1, 101);
    machine.cpu.set_register(2, 202);
    machine.cpu.set_register(3, 303);

    machine.memory.write_byte(105, 0x32);
    machine.memory.write_byte(106, 0x33);
    machine.memory.write_byte(107, 0x34);
    machine.memory.write_byte(108, 0x35);

    TestCommon<> test_common(&machine);
    test_common.set_test_functions({fetch, decode, execute, mem_access, writeback});

    /* add x3, x1, x2 */
    std::vector<u8> data1 = {0xB3, 0x81, 0x20, 0x00};

    if (test_common.set_memory(data1, 0).status == TestStatus::Failure) {
        return 1;
    }

    auto test_result = test_common.run();
    auto payload     = test_result.payload;

    std::print("The result value of data1: {}\n", payload.value);
    assert(payload.value == 303);
    assert(machine.cpu.get_register(RiscvRegister::X3) == 303);

    /* addi x3, x1, 10 */
    std::vector<u8> data2 = {0x93, 0x81, 0xA0, 0x00};

    if (test_common.reset_memory(data2, 0, 0).status == TestStatus::Failure) {
        return 1;
    }

    test_result = test_common.run();
    payload     = test_result.payload;

    std::print("The result value of data2: {}\n", payload.value);
    assert(payload.value == 111);
    assert(machine.cpu.get_register(RiscvRegister::X3) == 111);

    /* addi x3, x1, -10 */
    std::vector<u8> data3 = {0x93, 0x81, 0x60, 0xFF};

    if (test_common.reset_memory(data3, 0, 0).status == TestStatus::Failure) {
        return 1;
    }

    test_result = test_common.run();
    payload     = test_result.payload;

    std::print("The result value of data3: {}\n", payload.value);
    assert(payload.value == 91);
    assert(machine.cpu.get_register(RiscvRegister::X3) == 91);

    /* lw x3, 4(x1)  */
    std::vector<u8> data4 = {0x83, 0xA1, 0x40, 0x00};

    if (test_common.reset_memory(data4, 0, 0).status == TestStatus::Failure) {
        return 1;
    }

    test_result = test_common.run();
    payload     = test_result.payload;

    std::print("The result value of data4: 0x{:x}\n", payload.value);
    assert(payload.value == 0x35343332);
    assert(machine.cpu.get_register(RiscvRegister::X3) == 0x35343332);

    /* jal x1, +8 */
    std::vector<u8> data5 = {0xEF, 0x00, 0x80, 0x00};

    if (test_common.reset_memory(data5, 0, 0).status == TestStatus::Failure) {
        return 1;
    }

    test_result = test_common.run();
    payload     = test_result.payload;

    std::print("The result value of data5: {}\n", payload.value);
    assert(payload.value == 8);
    assert(machine.cpu.get_register(RiscvRegister::X1) == 4);

    std::print("\nEnd of Test Writeback\n");
    std::print("==================================================\n\n");

    return 0;
}
