#include <cassert>
#include <cstdio>
#include <functional>
#include <memory>
#include <print>
#include <vector>

#include "functional.hpp"
#include "machine.hpp"
#include "pipeline.hpp"

/*
 * Tests for the functional reference engine:
 * 1. hand-calculated results for each supported instruction,
 * 2. faults leave registers, memory and the PC unchanged,
 * 3. the functional engine and the pipeline agree on whole programs.
 * Encodings come from riscv64-linux-gnu-as -march=rv32i.
 */

static constexpr u32 EOP_WORD = 0xFF000000;
static constexpr u32 RAM_END  = MEMORY_SIZE;

using Setup = std::function<void(Machine &)>;

/* each Machine holds 1 MiB of RAM, so keep it off the stack */
static std::unique_ptr<Machine> make_machine(std::vector<u32> words, const Setup &setup = {})
{
    auto machine = std::make_unique<Machine>();

    words.push_back(EOP_WORD);
    for (u32 i = 0; i < words.size(); i++) {
        bool ok = machine->memory.write_word(4 * i, words[i]);
        assert(ok);
    }
    machine->cpu.set_pc(0);

    if (setup) {
        setup(*machine);
    }

    return machine;
}

static u32 reg(const Machine &machine, u32 idx) { return machine.cpu.get_register(idx).value(); }

static StepResult run(Machine *machine) { return functional_run(machine, 1000); }

static void assert_ended(const StepResult &result) { assert(result.status == StepStatus::Ended); }

static void assert_fault(const StepResult &result, u32 pc, CpuError error)
{
    assert(result.status == StepStatus::Fault);
    assert(result.pc == pc);
    assert(result.error == error);
}

/* ---------- 1. instruction semantics ---------- */

static void test_arithmetic()
{
    auto machine = make_machine(
        {
            0x002081b3, // add  x3, x1, x2
            0xffb00213, // addi x4, x0, -5
            0x00700013, // addi x0, x0, 7
        },
        [](Machine &m) {
            m.cpu.set_register(1u, 0xFFFFFFFF);
            m.cpu.set_register(2u, 1);
        });

    assert_ended(run(machine.get()));
    assert(reg(*machine, 3) == 0);          /* 32-bit wraparound */
    assert(reg(*machine, 4) == 0xFFFFFFFB); /* negative immediate */
    assert(reg(*machine, 0) == 0);          /* x0 write discarded */
    assert(machine->cpu.get_pc() == 12);    /* stopped at EOP */
}

static void test_load_store()
{
    auto machine = make_machine(
        {
            0x10102023, // sw x1, 0x100(x0)
            0x10002103, // lw x2, 0x100(x0)
            0xff02a183, // lw x3, -16(x5)
        },
        [](Machine &m) {
            m.cpu.set_register(1u, 0x12345678);
            m.cpu.set_register(5u, 0x110);
        });

    assert_ended(run(machine.get()));
    /* little endian: lowest address holds the lowest byte */
    assert(machine->memory.data[0x100] == 0x78 && machine->memory.data[0x101] == 0x56);
    assert(machine->memory.data[0x102] == 0x34 && machine->memory.data[0x103] == 0x12);
    assert(reg(*machine, 2) == 0x12345678);
    assert(reg(*machine, 3) == 0x12345678); /* negative offset */
}

static void test_last_word_of_memory()
{
    auto machine = make_machine(
        {
            0xfe122e23, // sw x1, -4(x4)
            0xffc22103, // lw x2, -4(x4)
        },
        [](Machine &m) {
            m.cpu.set_register(1u, 0xCAFEF00D);
            m.cpu.set_register(4u, RAM_END);
        });

    assert_ended(run(machine.get()));
    assert(reg(*machine, 2) == 0xCAFEF00D);
}

static void test_loop()
{
    auto machine = make_machine({
        0x00300093, // 0x00: addi x1, x0, 3
        0x00000113, // 0x04: addi x2, x0, 0
        0x00110113, // 0x08: loop: addi x2, x2, 1
        0xfff08093, // 0x0C: addi x1, x1, -1
        0x00008463, // 0x10: beq  x1, x0, +8 (to EOP)
        0xff5ff06f, // 0x14: jal  x0, -12 (to loop)
    });

    assert_ended(run(machine.get()));
    assert(reg(*machine, 1) == 0 && reg(*machine, 2) == 3);
}

static void test_backward_branch()
{
    auto machine = make_machine({
        0x00c0006f, // 0x00: jal  x0, +12 (to 0x0C)
        0x00900293, // 0x04: addi x5, x0, 9
        EOP_WORD,   // 0x08
        0xfe000ce3, // 0x0C: beq  x0, x0, -8 (to 0x04)
    });

    assert_ended(run(machine.get()));
    assert(reg(*machine, 5) == 9);
    assert(machine->cpu.get_pc() == 0x08);
}

static void test_not_taken_branch()
{
    auto machine = make_machine({
        0x00100093, // addi x1, x0, 1
        0x00008463, // beq  x1, x0, +8 (not taken)
        0x00100313, // addi x6, x0, 1
    });

    assert_ended(run(machine.get()));
    assert(reg(*machine, 6) == 1);
}

static void test_jal_link()
{
    auto machine = make_machine({
        0x008000ef, // 0x00: jal  x1, +8 (to EOP)
        0x00200113, // 0x04: addi x2, x0, 2 (skipped)
    });

    assert_ended(run(machine.get()));
    assert(reg(*machine, 1) == 4 && reg(*machine, 2) == 0);
}

/* ---------- 2. faults change nothing ---------- */

static void test_unsupported_instruction()
{
    auto machine = make_machine(
        {
            0x00500093, // 0x00: addi x1, x0, 5
            0x401081b3, // 0x04: sub  x3, x1, x1 (not supported yet)
        },
        [](Machine &m) { m.cpu.set_register(3u, 99); });

    assert_fault(run(machine.get()), 0x04, CpuError::InvalidInstruction);
    assert(reg(*machine, 1) == 5);  /* older instruction completed */
    assert(reg(*machine, 3) == 99); /* faulting instruction had no effect */
    assert(machine->cpu.get_pc() == 0x04);
}

static void test_all_zero_word()
{
    auto machine = make_machine({
        0x00500093, // 0x00: addi x1, x0, 5
        0x00000000, // 0x04: defined illegal instruction
    });

    assert_fault(run(machine.get()), 0x04, CpuError::InvalidInstruction);
}

static void test_misaligned_load()
{
    auto machine = make_machine({0x10202103}, // lw x2, 0x102(x0)
                                [](Machine &m) { m.cpu.set_register(2u, 99); });

    assert_fault(run(machine.get()), 0, CpuError::MisalignedAddress);
    assert(reg(*machine, 2) == 99);
}

static void test_misaligned_store()
{
    auto machine = make_machine({0x101020a3}, // sw x1, 0x101(x0)
                                [](Machine &m) { m.cpu.set_register(1u, 0xFFFFFFFF); });

    assert_fault(run(machine.get()), 0, CpuError::MisalignedAddress);
    for (u32 addr = 0x100; addr < 0x108; addr++) {
        assert(machine->memory.data[addr] == 0);
    }
}

static void test_load_out_of_range()
{
    auto machine = make_machine({0x00022103}, // lw x2, 0(x4)
                                [](Machine &m) {
                                    m.cpu.set_register(2u, 99);
                                    m.cpu.set_register(4u, RAM_END);
                                });

    assert_fault(run(machine.get()), 0, CpuError::InvalidMemoryAccess);
    assert(reg(*machine, 2) == 99);
}

static void test_store_out_of_range()
{
    auto machine = make_machine({0x00122023}, // sw x1, 0(x4)
                                [](Machine &m) {
                                    m.cpu.set_register(1u, 0xFFFFFFFF);
                                    m.cpu.set_register(4u, RAM_END);
                                });

    assert_fault(run(machine.get()), 0, CpuError::InvalidMemoryAccess);
}

static void test_write_word_is_all_or_nothing()
{
    auto m = make_machine({});

    /* the word at RAM_END - 3 has three valid bytes and one past the end */
    assert(!m->memory.write_word(RAM_END - 3, 0xFFFFFFFF));
    assert(m->memory.data[RAM_END - 3] == 0);
    assert(m->memory.data[RAM_END - 2] == 0);
    assert(m->memory.data[RAM_END - 1] == 0);

    /* addresses near 2^32 must not wrap around to the start of RAM */
    assert(!m->memory.read_word(0xFFFFFFFE).has_value());
}

static void test_misaligned_jump()
{
    auto machine = make_machine({0x006000ef}, // jal x1, +6
                                [](Machine &m) { m.cpu.set_register(1u, 99); });

    assert_fault(run(machine.get()), 0, CpuError::MisalignedAddress);
    assert(reg(*machine, 1) == 99); /* link register not written */
    assert(machine->cpu.get_pc() == 0);
}

static void test_fetch_out_of_range()
{
    auto machine = make_machine({});
    machine->cpu.set_pc(RAM_END);

    assert_fault(run(machine.get()), RAM_END, CpuError::InvalidMemoryAccess);
}

static void test_instruction_limit()
{
    auto machine = make_machine({0x0000006f}); // jal x0, 0 (loops forever)

    StepResult result = functional_run(machine.get(), 100);
    assert(result.status == StepStatus::Limit);
    assert(result.pc == 0);
}

/* ---------- 3. functional engine and pipeline agree ---------- */

static void compare_with_pipeline(const char *name, const std::vector<u32> &words,
                                  const Setup &setup = {})
{
    auto functional = make_machine(words, setup);
    auto pipelined  = make_machine(words, setup);

    u64        executed = 0;
    StepResult result   = functional_step(functional.get());
    while (result.status == StepStatus::Retired) {
        executed++;
        assert(executed < 1000);
        result = functional_step(functional.get());
    }
    assert_ended(result);

    PipelinePayload payload;
    do {
        payload = pipeline_tick(pipelined.get());
        assert(pipelined->stats.cycles < 5000);
    } while (!payload.is_end());
    assert(payload.state == PipelineState::Ended);

    bool same = executed == pipelined->stats.retired;
    for (u32 i = 0; i < 32; i++) {
        if (reg(*functional, i) != reg(*pipelined, i)) {
            std::print(stderr, "{}: x{} functional {} pipeline {}\n", name, i, reg(*functional, i),
                       reg(*pipelined, i));
            same = false;
        }
    }
    if (functional->memory.data != pipelined->memory.data) {
        std::print(stderr, "{}: memory differs\n", name);
        same = false;
    }
    if (executed != pipelined->stats.retired) {
        std::print(stderr, "{}: functional executed {}, pipeline retired {}\n", name, executed,
                   pipelined->stats.retired);
    }

    assert(same);
}

static void test_engines_agree()
{
    auto load_7 = [](Machine &m) { m.memory.write_word(0x100, 7); };

    compare_with_pipeline("independent", {0x00100093, 0x00200113, 0x00300193});
    compare_with_pipeline("alu forwarding", {0x00a00093, 0x01400113, 0x002081b3});
    compare_with_pipeline("load-use", {0x10002083, 0x001081b3}, load_7);
    compare_with_pipeline("load without use", {0x10002083, 0x000001b3}, load_7);
    compare_with_pipeline("taken branch", {0x00000663, 0x00100093, 0x00200113, 0x00300193});
    compare_with_pipeline("jump", {0x008000ef, 0x00200113, 0x00300193});
    compare_with_pipeline("not-taken branch", {0x00100093, 0x00008463, 0x00200113});
    compare_with_pipeline("backward branch", {0x00c0006f, 0x00900293, EOP_WORD, 0xfe000ce3});
    compare_with_pipeline("load/store", {0x10102023, 0x10002103, 0xff02a183}, [](Machine &m) {
        m.cpu.set_register(1u, 0x12345678);
        m.cpu.set_register(5u, 0x110);
    });

    /* the program from test_dependency.cpp */
    compare_with_pipeline("dependency",
                          {
                              0x00300093, // 0x00: addi x1, x0, 3
                              0x00000113, // 0x04: addi x2, x0, 0
                              0x00100193, // 0x08: addi x3, x0, 1
                              0x08000213, // 0x0C: addi x4, x0, 128
                              0x00110133, // 0x10: add  x2, x2, x1
                              0xfff08093, // 0x14: addi x1, x1, -1
                              0x00008463, // 0x18: beq  x1, x0, +8
                              0xff5ff06f, // 0x1C: jal  x0, -12
                              0x00222023, // 0x20: sw   x2, 0(x4)
                              0x00022283, // 0x24: lw   x5, 0(x4)
                              0x00328333, // 0x28: add  x6, x5, x3
                              0x00c0006f, // 0x2C: jal  x0, +12
                              0xfff00313, // 0x30: addi x6, x0, -1
                              0x00022023, // 0x34: sw   x0, 0(x4)
                          },
                          [](Machine &m) {
                              m.cpu.set_register(1u, 101);
                              m.cpu.set_register(2u, 202);
                          });
}

int main()
{
    std::print("==================================================\n");
    std::print("Test Functional:\n");

    test_arithmetic();
    test_load_store();
    test_last_word_of_memory();
    test_loop();
    test_backward_branch();
    test_not_taken_branch();
    test_jal_link();

    test_unsupported_instruction();
    test_all_zero_word();
    test_misaligned_load();
    test_misaligned_store();
    test_load_out_of_range();
    test_store_out_of_range();
    test_write_word_is_all_or_nothing();
    test_misaligned_jump();
    test_fetch_out_of_range();
    test_instruction_limit();

    test_engines_agree();

    std::print("All functional tests passed\n");
    std::print("\nEnd of Test Functional\n");
    std::print("==================================================\n\n");
    return 0;
}
