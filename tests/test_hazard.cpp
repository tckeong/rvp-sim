#include "test_common.hpp"

/*
 * Data-hazard tests: each case checks the final value and the cycle in which the
 * last instruction left WB. With no stalls, N instructions leave WB by cycle N + 4.
 */

static constexpr u32 EOP_WORD  = 0xFF000000;
static constexpr u32 LOAD_ADDR = 0x100;
static constexpr u32 COPY_ADDR = 0x104;

static u32 reg(const Machine &machine, u32 reg) { return machine.cpu.get_register(reg).value(); }

/* load words at address 0, append EOP, run until EOP leaves WB */
/* returns the cycle in which the last real instruction left WB */
static u64 run(Machine *machine, std::vector<u32> words)
{
    words.push_back(EOP_WORD);

    for (u32 i = 0; i < words.size(); i++) {
        bool success = machine->memory.write_word(i * 4, words[i]);
        assert(success);
    }
    machine->cpu.set_pc(0);

    u64             last_retire_cycle = 0;
    PipelinePayload payload;

    do {
        u64 retired = machine->stats.retired;
        payload     = pipeline_tick(machine);

        if (machine->stats.retired != retired) {
            last_retire_cycle = machine->stats.cycles;
        }

        /* guard against a hang */
        assert(machine->stats.cycles < 100);
    } while (!payload.is_end());

    assert(payload.state == PipelineState::Ended);
    return last_retire_cycle;
}

/* producer 1 older: in MEM while the consumer is in EXE */
static void test_forward_from_mem()
{
    Machine machine;

    u64 cycle = run(&machine, {
                                  0x00500093, // addi x1, x0, 5
                                  0x001081b3, // add  x3, x1, x1
                              });

    assert(reg(machine, 3) == 10);
    assert(cycle == 2 + 4);
}

/* producer 2 older: in WB while the consumer is in EXE */
static void test_forward_from_wb()
{
    Machine machine;

    u64 cycle = run(&machine, {
                                  0x00500093, // addi x1,  x0, 5
                                  0x00100513, // addi x10, x0, 1
                                  0x001081b3, // add  x3,  x1, x1
                              });

    assert(reg(machine, 3) == 10);
    assert(cycle == 3 + 4);
}

/* producer 3 older: in WB while the consumer is in ID */
static void test_id_bypass()
{
    Machine machine;

    u64 cycle = run(&machine, {
                                  0x00500093, // addi x1,  x0, 5
                                  0x00100513, // addi x10, x0, 1
                                  0x00100593, // addi x11, x0, 1
                                  0x001081b3, // add  x3,  x1, x1
                              });

    assert(reg(machine, 3) == 10);
    assert(cycle == 4 + 4);
}

/* producer 4 older: already in the register file when the consumer is in ID */
static void test_register_file()
{
    Machine machine;

    u64 cycle = run(&machine, {
                                  0x00500093, // addi x1,  x0, 5
                                  0x00100513, // addi x10, x0, 1
                                  0x00100593, // addi x11, x0, 1
                                  0x00100613, // addi x12, x0, 1
                                  0x001081b3, // add  x3,  x1, x1
                              });

    assert(reg(machine, 3) == 10);
    assert(cycle == 5 + 4);
}

/* MEM and WB both write x1: the consumer must see the newer value, from MEM */
static void test_newest_value_wins()
{
    Machine machine;

    u64 cycle = run(&machine, {
                                  0x00100093, // addi x1, x0, 1
                                  0x00200093, // addi x1, x0, 2
                                  0x000081b3, // add  x3, x1, x0
                              });

    assert(reg(machine, 3) == 2);
    assert(cycle == 3 + 4);
}

/* the loaded value is overwritten before anyone reads it: no stall */
static void test_load_then_overwrite()
{
    Machine machine;
    machine.memory.write_word(LOAD_ADDR, 7);

    u64 cycle = run(&machine, {
                                  0x10002083, // lw   x1, 0x100(x0)
                                  0x00200093, // addi x1, x0, 2
                                  0x000081b3, // add  x3, x1, x0
                              });

    assert(reg(machine, 3) == 2);
    assert(cycle == 3 + 4);
}

/* store data (rs2) comes from the load just before it: one stall */
static void test_load_then_store()
{
    Machine machine;
    machine.memory.write_word(LOAD_ADDR, 7);

    u64 cycle = run(&machine, {
                                  0x10002083, // lw x1, 0x100(x0)
                                  0x10102223, // sw x1, 0x104(x0)
                              });

    assert(machine.memory.read_word(COPY_ADDR) == 7);
    assert(cycle == 2 + 4 + 1);
}

/* a result written to x0 is never forwarded, whichever stage the writer is in */
static void test_x0_not_forwarded()
{
    Machine machine;

    u64 cycle = run(&machine, {
                                  0x00700013, // addi x0, x0, 7
                                  0x00000333, // add  x6, x0, x0   (writer in MEM)
                                  0x000003b3, // add  x7, x0, x0   (writer in WB)
                                  0x00000433, // add  x8, x0, x0   (writer in WB, read in ID)
                              });

    assert(reg(machine, 0) == 0);
    assert(reg(machine, 6) == 0);
    assert(reg(machine, 7) == 0);
    assert(reg(machine, 8) == 0);
    assert(cycle == 4 + 4);
}

/* a load into x0 has no consumers: no stall */
static void test_load_to_x0()
{
    Machine machine;
    machine.memory.write_word(LOAD_ADDR, 7);

    u64 cycle = run(&machine, {
                                  0x10002003, // lw  x0, 0x100(x0)
                                  0x00000333, // add x6, x0, x0
                              });

    assert(reg(machine, 6) == 0);
    assert(cycle == 2 + 4);
}

int main()
{
    TEST_OUTPUT_START("Hazard");

    test_forward_from_mem();
    test_forward_from_wb();
    test_id_bypass();
    test_register_file();
    test_newest_value_wins();
    test_load_then_overwrite();
    test_load_then_store();
    test_x0_not_forwarded();
    test_load_to_x0();

    std::print("\nAll hazard tests passed\n");

    TEST_OUTPUT_END("Hazard");
    return 0;
}