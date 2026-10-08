#include <cassert>
#include <print>

#include "test_common.hpp"
#include "fetch.hpp"
#include "decode.hpp"
#include "execute.hpp"
#include "machine.hpp"

int main(void) {
    std::print("==================================================\n");
    std::print("Test Execute:\n");

    Machine machine;

    machine.cpu.set_register(1, 101);
    machine.cpu.set_register(2, 202);
    machine.cpu.set_register(3, 303);

    TestCommon<> test_common(&machine);
    test_common.set_test_functions({fetch, decode, execute});

    /* add x3, x1, x2 */
    std::vector<u8> data1 = {0xB3, 0x81, 0x20, 0x00};

    if (test_common.set_memory(data1, 0).status == TestStatus::Failure) {
        return 1;
    }

    auto test_result = test_common.run();
    auto payload     = test_result.payload;

    std::print("The result value of data1: {}\n", payload.value);
    assert(payload.value == 303);

    /* addi x3, x1, 10 */
    std::vector<u8> data2 = {0x93, 0x81, 0xA0, 0x00};

    if (test_common.reset_memory(data2, 0, 0).status == TestStatus::Failure) {
        return 1;
    }

    test_result = test_common.run();
    payload     = test_result.payload;

    std::print("The result value of data2: {}\n", payload.value);
    assert(payload.value == 111);

    /* addi x3, x1, -10 */
    std::vector<u8> data3 = {0x93, 0x81, 0x60, 0xFF};

    if (test_common.reset_memory(data3, 0, 0).status == TestStatus::Failure) {
        return 1;
    }

    test_result = test_common.run();
    payload     = test_result.payload;

    std::print("The result value of data3: {}\n", payload.value);
    assert(payload.value == 91);

    /* lw x3, 4(x1)  */
    std::vector<u8> data4 = {0x83, 0xA1, 0x40, 0x00};

    if (test_common.reset_memory(data4, 0, 0).status == TestStatus::Failure) {
        return 1;
    }

    test_result = test_common.run();
    payload     = test_result.payload;

    std::print("The result value of data4: {}\n", payload.value);
    assert(payload.value == 105);

    /* sw x3, 4(x1) */
    std::vector<u8> data5 = {0x23, 0xA2, 0x30, 0x00};

    if (test_common.reset_memory(data5, 0, 0).status == TestStatus::Failure) {
        return 1;
    }

    test_result = test_common.run();
    payload     = test_result.payload;

    std::print("The result value of data5: {}\n", payload.value);
    assert(payload.value == 105);

    /* beq x1, x2, +8 */
    std::vector<u8> data6 = {0x63, 0x84, 0x20, 0x00};

    if (test_common.reset_memory(data6, 0, 0).status == TestStatus::Failure) {
        return 1;
    }

    test_result = test_common.run();
    payload     = test_result.payload;

    std::print("The result value of data6: {}\n", payload.value);
    assert(payload.value == 4);

    /* jal x1, +8 */
    std::vector<u8> data7 = {0xEF, 0x00, 0x80, 0x00};

    if (test_common.reset_memory(data7, 0, 0).status == TestStatus::Failure) {
        return 1;
    }

    test_result = test_common.run();
    payload     = test_result.payload;

    std::print("The result value of data7: {}\n", payload.value);
    assert(payload.value == 8);

    std::print("\nEnd of Test Execute\n");
    std::print("==================================================\n\n");

    return 0;
}
