#include "fetch.hpp"

#include "cpu.hpp"
#include "instruction.hpp"
#include "memory.hpp"
#include "cpu_error.hpp"
#include "pipeline_types.hpp"
#include "hazard.hpp"

/*
 * CLOCK_RISING_EDGE: do nothing
 * CLOCK_FALLING_EDGE: fetch the instruction from IF current pipeline register and store in IF next pipeline register
 * 
 * For branching, it modify pc in CLOCK_RISING_EDGE
 * Hence waiting in CLOCK_RISING_EDGE, and do the 
 * actual instruction reading in CLOCK_FALLING_EDGE
 */
PipelinePayload fetch(Machine *machine, ClockPhase clock_phase)
{
    if (clock_phase == ClockPhase::RisingEdge) {
        return machine->cpu.get_preg_IF(PregSlot::Next);
    }

    if (load_stall(machine)) {
        /* hold PC and IF next so the stalled instruction enters ID again */
        return machine->cpu.get_preg_IF(PregSlot::Next);
    }

    u32 instr_addr = machine->cpu.get_pc();

    MemResult result_byte1 = machine->memory.read_byte(instr_addr);
    MemResult result_byte2 = machine->memory.read_byte(instr_addr + 1);
    MemResult result_byte3 = machine->memory.read_byte(instr_addr + 2);
    MemResult result_byte4 = machine->memory.read_byte(instr_addr + 3);

    if (result_byte1.status == MemStatus::Error || result_byte2.status == MemStatus::Error ||
        result_byte3.status == MemStatus::Error || result_byte4.status == MemStatus::Error) {
        machine->cpu.set_error(CpuError::InvalidMemoryAccess);

        return PipelinePayload(PipelineState::Fault);
    }

    u8 byte1 = result_byte1.data;
    u8 byte2 = result_byte2.data;
    u8 byte3 = result_byte3.data;
    u8 byte4 = result_byte4.data;

    u32 instr_bytes = le2v(byte1, byte2, byte3, byte4);

    auto if_payload     = PipelinePayload(PipelineState::Running, instr_bytes);
    if_payload.instr.pc = instr_addr;

    machine->cpu.advance_pc();
    machine->cpu.set_preg_IF(PregSlot::Next, if_payload);

    return if_payload;
}
