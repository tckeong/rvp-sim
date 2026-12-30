#include "test_common.hpp"

int main(void)
{
    TEST_OUTPUT_START("Fetch");

    std::vector<u8> data{0xB3, 0x81, 0x20, 0x00, 0xB2, 0x82, 0x21, 0x00};

    Machine    machine;
    TestCommon test_common(&machine);

    test_common.set_test_functions({fetch});

    if (test_common.set_memory(data, 0).status == TestStatus::Failure) {
        return 1;
    }

    auto test_result = test_common.run_single_instruction();
    auto payload     = test_result.payload;

    std::print("Fetch successfully: 0x{:x}\n", payload.value);
    assert(payload.value == 0x002081B3);

    test_result = test_common.run_single_instruction();
    payload     = test_result.payload;

    std::print("Fetch successfully: 0x{:x}\n", payload.value);
    assert(payload.value == 0x002182B2);

    TEST_OUTPUT_END("Fetch");
    return 0;
}
