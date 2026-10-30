#include "mem_access.hpp"
#include "clock_phase.hpp"
#include "common.hpp"
#include "cpu.hpp"
#include "cpu_error.hpp"
#include "instruction.hpp"
#include "memory.hpp"
#include "pipeline_types.hpp"

PipelinePayload mem_access(Machine *machine, ClockPhase clock_phase)
{
    if (clock_phase == ClockPhase::RisingEdge) {
        auto exe_payload = machine->cpu.get_preg_EXE(PregSlot::Next);
        machine->cpu.set_preg_MEM(PregSlot::Current, exe_payload);

        if (exe_payload.instr.is_branch()) {
            if (exe_payload.value != exe_payload.instr.pc + 4) {
                machine->cpu.flush_pipeline_registers();
                machine->cpu.set_pc(exe_payload.value);
            }
        }

        auto mem_payload = machine->cpu.get_preg_MEM(PregSlot::Next);
        return mem_payload;
    }

    auto exe_payload = machine->cpu.get_preg_MEM(PregSlot::Current);
    if (!exe_payload.instr.is_mem_access()) {
        auto mem_payload = exe_payload;
        machine->cpu.set_preg_MEM(PregSlot::Next, mem_payload);

        return mem_payload;
    }

    PipelinePayload mem_payload;

    mem_payload.instr = exe_payload.instr;
    mem_payload.state = exe_payload.state;

    MemResult result_byte1;
    MemResult result_byte2;
    MemResult result_byte3;
    MemResult result_byte4;
    MemResult result_byte5;
    MemResult result_byte6;
    MemResult result_byte7;
    MemResult result_byte8;

    u32 addr;
    u32 data;

    u8 byte1;
    u8 byte2;
    u8 byte3;
    u8 byte4;
    u8 byte5;
    u8 byte6;
    u8 byte7;
    u8 byte8;

    switch (exe_payload.instr.operation) {
        case Operation::SW:
            addr = exe_payload.value;
            data = exe_payload.instr.rs2.value;

            byte1 = data & 0xFF;
            byte2 = (data >> 8) & 0xFF;
            byte3 = (data >> 16) & 0xFF;
            byte4 = (data >> 24) & 0xFF;

            result_byte1 = machine->memory.write_byte(addr, byte1);
            result_byte2 = machine->memory.write_byte(addr + 1, byte2);
            result_byte3 = machine->memory.write_byte(addr + 2, byte3);
            result_byte4 = machine->memory.write_byte(addr + 3, byte4);

            if (result_byte1.status == MemStatus::Error ||
                result_byte2.status == MemStatus::Error ||
                result_byte3.status == MemStatus::Error ||
                result_byte4.status == MemStatus::Error) {
                machine->cpu.set_error(CpuError::InvalidMemoryAccess);
                mem_payload.state = PipelineState::Fault;

                return mem_payload;
            }

            mem_payload.value = data;
            break;

        case Operation::LW:
            addr = exe_payload.value;

            result_byte1 = machine->memory.read_byte(addr);
            result_byte2 = machine->memory.read_byte(addr + 1);
            result_byte3 = machine->memory.read_byte(addr + 2);
            result_byte4 = machine->memory.read_byte(addr + 3);

            if (result_byte1.status == MemStatus::Error ||
                result_byte2.status == MemStatus::Error ||
                result_byte3.status == MemStatus::Error ||
                result_byte4.status == MemStatus::Error) {
                machine->cpu.set_error(CpuError::InvalidMemoryAccess);
                mem_payload.state = PipelineState::Fault;

                return mem_payload;
            }

            byte1 = result_byte1.data;
            byte2 = result_byte2.data;
            byte3 = result_byte3.data;
            byte4 = result_byte4.data;

            data              = le2v(byte1, byte2, byte3, byte4);
            mem_payload.value = data;

            break;

        default:
            break;
    }

    machine->cpu.set_preg_MEM(PregSlot::Next, mem_payload);
    return mem_payload;
}
