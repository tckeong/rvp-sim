#include "test_common.hpp"

int main()
{
    std::print("==================================================\n");
    std::print("Test Dependency:\n");

    std::vector<u8> data = {
        0x93, 0x00, 0x30, 0x00, // 0x00: addi x1, x0, 3
        0x13, 0x01, 0x00, 0x00, // 0x04: addi x2, x0, 0
        0x93, 0x01, 0x10, 0x00, // 0x08: addi x3, x0, 1
        0x13, 0x02, 0x00, 0x08, // 0x0C: addi x4, x0, 128

        0x33, 0x01, 0x11, 0x00, // 0x10: add  x2, x2, x1
        0x93, 0x80, 0xF0, 0xFF, // 0x14: addi x1, x1, -1
        0x63, 0x84, 0x00, 0x00, // 0x18: beq  x1, x0, +8
        0x6F, 0xF0, 0x5F, 0xFF, // 0x1C: jal  x0, -12

        0x23, 0x20, 0x22, 0x00, // 0x20: sw   x2, 0(x4)
        0x83, 0x22, 0x02, 0x00, // 0x24: lw   x5, 0(x4)
        0x33, 0x83, 0x32, 0x00, // 0x28: add  x6, x5, x3
        0x6F, 0x00, 0xC0, 0x00, // 0x2C: jal  x0, +12

        0x13, 0x03, 0xF0, 0xFF, // 0x30: addi x6, x0, -1
        0x23, 0x20, 0x02, 0x00, // 0x34: sw   x0, 0(x4)
        0x00, 0x00, 0x00, 0xFF  // eop
    };

    Machine machine;

    machine.cpu.set_register(RiscvRegisterName::X1, 101);
    machine.cpu.set_register(RiscvRegisterName::X2, 202);

    TestCommon test_common(&machine);
    test_common.set_test_functions({fetch, decode, execute, mem_access, writeback});

    if (test_common.reset(data, 0, 0).status == TestStatus::Failure) {
        return 1;
    }

    auto test_result = test_common.run_until_eop();

    if (test_result.status == TestStatus::Failure) {
        return 1;
    }

    std::print("x1: {}, x2: {}, x3: {}, x4: {}, x5: {}, x6: {}\n",
               *machine.cpu.get_register(RiscvRegisterName::X1),
               *machine.cpu.get_register(RiscvRegisterName::X2),
               *machine.cpu.get_register(RiscvRegisterName::X3),
               *machine.cpu.get_register(RiscvRegisterName::X4),
               *machine.cpu.get_register(RiscvRegisterName::X5),
               *machine.cpu.get_register(RiscvRegisterName::X6));

    assert(machine.cpu.get_register(RiscvRegisterName::X1) == 0);
    assert(machine.cpu.get_register(RiscvRegisterName::X2) == 6);
    assert(machine.cpu.get_register(RiscvRegisterName::X3) == 1);
    assert(machine.cpu.get_register(RiscvRegisterName::X4) == 128);
    assert(machine.cpu.get_register(RiscvRegisterName::X5) == 6);
    assert(machine.cpu.get_register(RiscvRegisterName::X6) == 7);

    std::print("\nEnd of Test Dependency\n");
    std::print("==================================================\n\n");
    return 0;
}