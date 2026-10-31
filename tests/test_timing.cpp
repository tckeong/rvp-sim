#include <cassert>
#include <print>
#include <vector>

#include "machine.hpp"
#include "pipeline.hpp"

/*
 * Cycle-count tests for the timing rules in the README.
 * With no stalls, N instructions leave WB by cycle N + 4.
 * Each case checks the cycle in which its last instruction left WB.
 */

static constexpr u32 EOP_WORD = 0xFF000000;

static u32 reg(const Machine &machine, u32 idx) { return machine.cpu.get_register(idx).value(); }

/* load words at address 0, append EOP, run until EOP leaves WB */
/* returns the cycle in which the last real instruction left WB */
static u64 run(Machine &machine, std::vector<u32> words)
{
    words.push_back(EOP_WORD);

    std::vector<u8> bytes;
    for (u32 word : words) {
        for (u32 i = 0; i < 4; i++) {
            bytes.push_back((word >> (8 * i)) & 0xFF);
        }
    }

    MachineStatus status = machine.set_memory(bytes, 0);
    assert(status.state == MachineState::Running);
    machine.cpu.set_pc(0);

    u64             last_retire_cycle = 0;
    PipelinePayload payload;

    do {
        u64 retired = machine.stats.retired;
        payload     = pipeline_tick(&machine);

        if (machine.stats.retired != retired) {
            last_retire_cycle = machine.stats.cycles;
        }

        /* guard against a hang */
        assert(machine.stats.cycles < 100);
    } while (!payload.is_end());

    assert(payload.state == PipelineState::Ended);
    return last_retire_cycle;
}

static void test_single_instruction()
{
    Machine machine;

    u64 cycle = run(machine, {
                                 0x00100093, // addi x1, x0, 1
                             });

    assert(cycle == 1 + 4);
    assert(machine.stats.retired == 1);
    /* EOP leaves WB one cycle later; it ends the run but is not counted as retired */
    assert(machine.stats.cycles == 1 + 4 + 1);
    assert(reg(machine, 1) == 1);
}

static void test_independent_instructions()
{
    Machine machine;

    u64 cycle = run(machine, {
                                 0x00100093, // addi x1, x0, 1
                                 0x00200113, // addi x2, x0, 2
                                 0x00300193, // addi x3, x0, 3
                             });

    assert(cycle == 3 + 4);
    assert(machine.stats.retired == 3);
    assert(reg(machine, 1) == 1 && reg(machine, 2) == 2 && reg(machine, 3) == 3);
}

/* ALU result used by the next instruction: forwarded, no stall */
static void test_alu_forwarding()
{
    Machine machine;

    u64 cycle = run(machine, {
                                 0x00a00093, // addi x1, x0, 10
                                 0x01400113, // addi x2, x0, 20
                                 0x002081b3, // add  x3, x1, x2
                             });

    assert(cycle == 3 + 4);
    assert(reg(machine, 3) == 30);
}

/* load result used by the next instruction: one stall cycle */
static void test_load_use_stall()
{
    Machine machine;

    MachineStatus status = machine.set_memory({7, 0, 0, 0}, 0x100);
    assert(status.state == MachineState::Running);

    u64 cycle = run(machine, {
                                 0x10002083, // lw  x1, 0x100(x0)
                                 0x001081b3, // add x3, x1, x1
                             });

    assert(cycle == 2 + 4 + 1);
    assert(machine.stats.retired == 2);
    assert(reg(machine, 3) == 14);
}

/* load followed by an instruction that does not read its result: no stall */
static void test_load_without_use()
{
    Machine machine;

    MachineStatus status = machine.set_memory({7, 0, 0, 0}, 0x100);
    assert(status.state == MachineState::Running);

    u64 cycle = run(machine, {
                                 0x10002083, // lw  x1, 0x100(x0)
                                 0x000001b3, // add x3, x0, x0
                             });

    assert(cycle == 2 + 4);
    assert(reg(machine, 1) == 7);
}

/* taken branch: the two younger instructions are flushed (2-cycle penalty) */
static void test_taken_branch()
{
    Machine machine;

    u64 cycle = run(machine, {
                                 0x00000663, // 0x00: beq  x0, x0, +12 (to 0x0C)
                                 0x00100093, // 0x04: addi x1, x0, 1   (flushed)
                                 0x00200113, // 0x08: addi x2, x0, 2   (flushed)
                                 0x00300193, // 0x0C: addi x3, x0, 3
                             });

    assert(cycle == 2 + 4 + 2);
    assert(machine.stats.retired == 2);
    assert(reg(machine, 1) == 0 && reg(machine, 2) == 0 && reg(machine, 3) == 3);
}

/* jump: same 2-cycle penalty as a taken branch */
static void test_jump()
{
    Machine machine;

    u64 cycle = run(machine, {
                                 0x008000ef, // 0x00: jal  x1, +8 (to 0x08)
                                 0x00200113, // 0x04: addi x2, x0, 2 (flushed)
                                 0x00300193, // 0x08: addi x3, x0, 3
                             });

    assert(cycle == 2 + 4 + 2);
    assert(machine.stats.retired == 2);
    assert(reg(machine, 1) == 4 && reg(machine, 2) == 0 && reg(machine, 3) == 3);
}

/* not-taken branch: no penalty */
static void test_not_taken_branch()
{
    Machine machine;

    u64 cycle = run(machine, {
                                 0x00100093, // 0x00: addi x1, x0, 1
                                 0x00008463, // 0x04: beq  x1, x0, +8 (not taken)
                                 0x00200113, // 0x08: addi x2, x0, 2
                             });

    assert(cycle == 3 + 4);
    assert(machine.stats.retired == 3);
    assert(reg(machine, 2) == 2);
}

int main()
{
    std::print("==================================================\n");
    std::print("Test Timing:\n");

    test_single_instruction();
    test_independent_instructions();
    test_alu_forwarding();
    test_load_use_stall();
    test_load_without_use();
    test_taken_branch();
    test_jump();
    test_not_taken_branch();

    std::print("All timing tests passed\n");
    std::print("\nEnd of Test Timing\n");
    std::print("==================================================\n\n");
    return 0;
}
