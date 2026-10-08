#include "writeback.hpp"
#include "clock_phase.hpp"
#include "cpu.hpp"
#include "instruction.hpp"

/*
 * Writeback stage of the pipeline.
 * Clock Rising Edge: fetch the MEM next pipeline register and store to WB current pipeline register. Return previous WB next pipeline register
 * Clock Falling Edge: write back the result to the register file and store to WB next pipeline register. Return the result of the write back.
 */
PipelinePayload writeback(Machine *machine, ClockPhase clock_phase) {
    if (clock_phase == ClockPhase::RisingEdge) {
        auto mem_payload = machine->cpu.get_preg_MEM(PregSlot::Next);
        machine->cpu.set_preg_WB(PregSlot::Current, mem_payload);

        auto wb_payload = machine->cpu.get_preg_WB(PregSlot::Next);
        return wb_payload;
    }

    auto mem_payload = machine->cpu.get_preg_WB(PregSlot::Current);

    switch (mem_payload.instr.operation) {
        case Operation::ADD:
        case Operation::ADDI:
        case Operation::LW:
            machine->cpu.set_register(mem_payload.instr.rd, mem_payload.value);
            break;
        case Operation::JAL:
            machine->cpu.set_register(mem_payload.instr.rd, mem_payload.instr.pc + 4);
            break;
        default:
            break;
    }

    auto wb_payload = mem_payload;
    machine->cpu.set_preg_WB(PregSlot::Next, wb_payload);

    return wb_payload;
}
