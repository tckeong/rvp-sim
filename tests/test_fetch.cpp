#include <print>
#include <cassert>
#include <vector>

#include "test_common.hpp"
#include "machine.hpp"
#include "fetch.hpp"
#include "pipeline_types.hpp"

int main(void) {
    std::print("==================================================\n");
    std::print("Test Fetch:\n");

    std::vector<u8> data{0xB3, 0x81, 0x20, 0x00, 0xB2, 0x82, 0x21, 0x00};

    Machine      machine;
    TestCommon<> test_common(&machine);

    test_common.set_test_functions({fetch});

    if (test_common.set_memory(data, 0).status == TestStatus::Failure) {
        return 1;
    }

    auto test_result = test_common.run();
    auto payload     = test_result.payload;

    std::print("Fetch successfully: 0x{:x}\n", payload.value);
    assert(payload.value == 0x002081B3);

    test_result = test_common.run();
    payload     = test_result.payload;

    std::print("Fetch successfully: 0x{:x}\n", payload.value);
    assert(payload.value == 0x002182B2);

    std::print("\nEnd of Test Fetch\n");
    std::print("==================================================\n\n");
    return 0;
}
