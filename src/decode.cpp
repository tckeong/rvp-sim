#include "decode.hpp"

#include "cpu.hpp"
#include "instruction.hpp"
#include "pipeline_types.hpp"

static u32 resolve_sign_extend(u32 value, u8 bits)
{
    u32 sign = 1 << (bits - 1);
    return (value ^ sign) - sign;
}

static void resolve_values(Machine *machine, Instruction *instr)
{
    Operation operation = instr->operation;

    u32 rs1_value;
    u32 rs2_value;
    u32 imm_value;

    switch (operation) {
        case Operation::ADD: {
            rs1_value = machine->cpu.get_register(instr->rs1);
            rs2_value = machine->cpu.get_register(instr->rs2);

            instr->rs1 = rs1_value;
            instr->rs2 = rs2_value;

            break;
        }
        case Operation::ADDI: {
            rs1_value = machine->cpu.get_register(instr->rs1);
            imm_value = resolve_sign_extend(instr->imm, 12);

            instr->rs1 = rs1_value;
            instr->imm = imm_value;

            break;
        }
        case Operation::LW: {
            rs1_value = machine->cpu.get_register(instr->rs1);
            imm_value = resolve_sign_extend(instr->imm, 12);

            instr->rs1 = rs1_value;
            instr->imm = imm_value;

            break;
        }
        case Operation::SW: {
            rs1_value = machine->cpu.get_register(instr->rs1);
            rs2_value = machine->cpu.get_register(instr->rs2);
            imm_value = resolve_sign_extend(instr->imm, 12);

            instr->rs1 = rs1_value;
            instr->rs2 = rs2_value;
            instr->imm = imm_value;

            break;
        }
        case Operation::BEQ: {
            rs1_value = machine->cpu.get_register(instr->rs1);
            rs2_value = machine->cpu.get_register(instr->rs2);
            imm_value = resolve_sign_extend(instr->imm, 13);

            instr->rs1 = rs1_value;
            instr->rs2 = rs2_value;
            instr->imm = imm_value;

            break;
        }
        case Operation::JAL: {
            imm_value  = resolve_sign_extend(instr->imm, 21);
            instr->imm = imm_value;

            break;
        }
        default:
            /*
             * EOP
             * NOP
             */
            break;
    }
}

/*
 * Clock Rising Edge: store the IF current pipeline register to ID current pipeline register. Return previous ID next pipeline register
 * Clock Falling Edge: decode the instruction in ID current pipeline register and store to ID next pipeline
 */
PipelinePayload decode(Machine *machine, ClockPhase clock_phase)
{
    if (clock_phase == ClockPhase::RisingEdge) {
        auto if_payload = machine->cpu.get_preg_IF(PregSlot::Next);
        machine->cpu.set_preg_ID(PregSlot::Current, if_payload);

        auto id_payload = machine->cpu.get_preg_ID(PregSlot::Next);
        return id_payload;
    }

    auto if_payload  = machine->cpu.get_preg_ID(PregSlot::Current);
    u32  instr_bytes = if_payload.value;

    Instruction instr(instr_bytes);
    instr.pc = if_payload.instr.pc;

    resolve_values(machine, &instr);

    PipelinePayload id_payload;

    id_payload.instr = instr;
    id_payload.state =
        instr.operation == Operation::EOP ? PipelineState::Ended : PipelineState::Running;

    machine->cpu.set_preg_ID(PregSlot::Next, id_payload);
    return id_payload;
}
