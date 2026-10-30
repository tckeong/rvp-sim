#include "decode.hpp"

#include "cpu.hpp"
#include "instruction.hpp"
#include "pipeline_types.hpp"
#include "hazard.hpp"

static u32 resolve_sign_extend(u32 value, u8 bits)
{
    u32 sign = 1 << (bits - 1);
    return (value ^ sign) - sign;
}

static void resolve_values(Machine *machine, Instruction *instr)
{
    instr->rs1.value = read_register(machine, instr->rs1.idx);
    instr->rs2.value = read_register(machine, instr->rs2.idx);

    switch (instr->operation) {
        case Operation::ADDI:
        case Operation::LW:
        case Operation::SW:
            instr->imm = resolve_sign_extend(instr->imm, 12);
            break;

        case Operation::BEQ:
            instr->imm = resolve_sign_extend(instr->imm, 13);
            break;

        case Operation::JAL:
            instr->imm = resolve_sign_extend(instr->imm, 21);
            break;

        default:
            /*
             * ADD: no immediate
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

    if (load_stall(machine)) {
        /* send a bubble to EX; ID current is latched again from IF next on the next rising edge */
        PipelinePayload bubble;
        machine->cpu.set_preg_ID(PregSlot::Next, bubble);
        return bubble;
    }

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
