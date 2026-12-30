#include "test_common.hpp"

/* Machine::reset() tests: a used machine must behave exactly like a new one */

/* write the program at address 0 */
static void load(Machine *machine, const std::vector<u32> &words)
{
    for (u32 i = 0; i < words.size(); i++) {
        bool written = machine->memory.write_word(i * 4, words[i]);
        assert(written);
    }
}

/* pipeline registers are not compared here; running a program afterwards exposes leftovers */
static void assert_same_state(Machine *m1, Machine *m2)
{
    for (u32 i = 0; i < REGISTER_COUNT; i++) {
        assert(m1->cpu.get_register(i) == m2->cpu.get_register(i));
    }

    assert(m1->cpu.get_pc() == m2->cpu.get_pc());
    assert(m1->cpu.error_message() == m2->cpu.error_message());
    assert(m1->memory.data == m2->memory.data);
    assert(m1->stats.cycles == m2->stats.cycles);
    assert(m1->stats.retired == m2->stats.retired);
}

/* stop the first program after `cycles` cycles, reset, then run a second program */
static void test_reset_after(u32 cycles)
{
    /* writes a register or memory in every slot, so any leftover is visible */
    const std::vector<u32> first = {
        0x00500093, // addi x1, x0, 5
        0x10102223, // sw   x1, 0x104(x0)
        0x10402103, // lw   x2, 0x104(x0)
        0x001081b3, // add  x3, x1, x1
        0x00100513, // addi x10, x0, 1
        0x00100593, // addi x11, x0, 1
        0x00100613, // addi x12, x0, 1
    };
    const std::vector<u32> second = {
        0x00200213, // addi x4, x0, 2
        0xFF000000, // eop
    };

    Machine used;
    Machine fresh;

    load(&used, first);
    for (u32 i = 0; i < cycles; i++) {
        pipeline_tick(&used);
    }
    used.cpu.set_error(CpuError::InvalidMemoryAccess);

    used.reset();
    assert_same_state(&used, &fresh);

    load(&used, second);
    load(&fresh, second);

    PipelinePayload payload;
    do {
        payload = pipeline_tick(&used);
        pipeline_tick(&fresh);

        /* compare every cycle: a leftover instruction shows up as soon as it reaches WB */
        assert_same_state(&used, &fresh);

        /* guard against a hang */
        assert(used.stats.cycles < 100);
    } while (!payload.is_end());

    assert(payload.state == PipelineState::Ended);
}

int main()
{
    TEST_OUTPUT_START("Reset");

    for (u32 cycles = 0; cycles <= 12; cycles++) {
        test_reset_after(cycles);
    }

    std::print("All reset tests passed\n");

    TEST_OUTPUT_END("Reset");
    return 0;
}