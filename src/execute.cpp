#include "execute.hpp"

#include "clock_phase.hpp"
#include "cpu.hpp"
#include "instruction.hpp"
#include "pipeline_types.hpp"
#include "hazard.hpp"

u32 compute(const Instruction &instr, u32 rs1, u32 rs2)
{
    switch (instr.operation) {
        case Operation::ADD:
            return rs1 + rs2;

        case Operation::ADDI:
        case Operation::LW:
        case Operation::SW:
            return rs1 + instr.imm;

        case Operation::BEQ:
            return rs1 == rs2 ? instr.pc + instr.imm : instr.pc + 4;

        case Operation::JAL:
            return instr.pc + instr.imm;

        default:
            return 0;
    }
}

/*
 * Clock Rising Edge: fetch the ID next pipeline register and store to EXE current pipeline register. Return previous EXE next pipeline register
 * Clock Falling Edge: execute the instruction in EXE current pipeline register and store to EXE next pipeline register
 * Return the result of the execution.
 */
PipelinePayload execute(Machine *machine, ClockPhase clock_phase)
{
    if (clock_phase == ClockPhase::RisingEdge) {
        auto id_result = machine->cpu.get_preg_ID(PregSlot::Next);
        machine->cpu.set_preg_EXE(PregSlot::Current, id_result);

        auto exe_payload = machine->cpu.get_preg_EXE(PregSlot::Next);
        return exe_payload;
    }

    auto        id_payload = machine->cpu.get_preg_EXE(PregSlot::Current);
    Instruction instr      = id_payload.instr;

    PipelinePayload exe_payload;

    exe_payload.instr = instr;
    exe_payload.state = id_payload.state;

    exe_payload.instr.rs1.value = forward_operand(machine, exe_payload.instr.rs1);
    exe_payload.instr.rs2.value = forward_operand(machine, exe_payload.instr.rs2);

    exe_payload.value =
        compute(exe_payload.instr, exe_payload.instr.rs1.value, exe_payload.instr.rs2.value);

    machine->cpu.set_preg_EXE(PregSlot::Next, exe_payload);
    return exe_payload;
}
