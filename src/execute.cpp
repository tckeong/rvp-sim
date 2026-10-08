#include "execute.hpp"

#include "clock_phase.hpp"
#include "cpu.hpp"
#include "instruction.hpp"
#include "pipeline_types.hpp"

/*
 * Clock Rising Edge: fetch the ID next pipeline register and store to EXE current pipeline register. Return previous EXE next pipeline register
 * Clock Falling Edge: execute the instruction in EXE current pipeline register and store to EXE next pipeline register
 * Return the result of the execution.
 */
PipelinePayload execute(Machine *machine, ClockPhase clock_phase) {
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
    exe_payload.state = PipelineState::Running;

    switch (instr.operation) {
        case Operation::ADD: {
            exe_payload.value = instr.rs1 + instr.rs2;
            break;
        }

        case Operation::ADDI: {
            exe_payload.value = instr.rs1 + instr.imm;
            break;
        }

        case Operation::LW: {
            exe_payload.value = instr.rs1 + instr.imm;
            break;
        }

        case Operation::SW: {
            exe_payload.value = instr.rs1 + instr.imm;
            break;
        }

        case Operation::BEQ: {
            u32 diff          = instr.rs1 - instr.rs2;
            exe_payload.value = (diff == 0) ? instr.pc + instr.imm : instr.pc + 4;

            break;
        }

        case Operation::JAL: {
            exe_payload.value = instr.pc + instr.imm;
            break;
        }

        default:
            break;
    }

    machine->cpu.set_preg_EXE(PregSlot::Next, exe_payload);
    return exe_payload;
}
