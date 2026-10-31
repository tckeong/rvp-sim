#include "functional.hpp"

#include "execute.hpp"
#include "instruction.hpp"

static StepResult fault(u32 pc, CpuError error) { return {StepStatus::Fault, pc, error}; }

StepResult functional_step(Machine *machine)
{
    u32 pc = machine->cpu.get_pc();

    auto instr_bytes = machine->memory.read_word(pc);
    if (!instr_bytes) {
        return fault(pc, CpuError::InvalidMemoryAccess);
    }

    Instruction instr(*instr_bytes);
    instr.pc = pc;

    /* no forwarding needed: every older instruction has already completed */
    u32 rs1     = machine->cpu.get_register(instr.rs1.idx).value_or(0);
    u32 rs2     = machine->cpu.get_register(instr.rs2.idx).value_or(0);
    u32 result  = compute(instr, rs1, rs2);
    u32 next_pc = pc + 4;

    switch (instr.operation) {
        case Operation::EOP:
            return {StepStatus::Ended, pc, CpuError::NoError};

        case Operation::NOP:
            /* there are no bubbles here, so NOP only comes from an unrecognised encoding */
            return fault(pc, CpuError::InvalidInstruction);

        case Operation::ADD:
        case Operation::ADDI:
            machine->cpu.set_register(instr.rd.idx, result);
            break;

        case Operation::LW: {
            if (result % 4 != 0) {
                return fault(pc, CpuError::MisalignedAddress);
            }

            auto data = machine->memory.read_word(result);
            if (!data) {
                return fault(pc, CpuError::InvalidMemoryAccess);
            }

            machine->cpu.set_register(instr.rd.idx, *data);
            break;
        }

        case Operation::SW:
            if (result % 4 != 0) {
                return fault(pc, CpuError::MisalignedAddress);
            }

            if (!machine->memory.write_word(result, rs2)) {
                return fault(pc, CpuError::InvalidMemoryAccess);
            }
            break;

        case Operation::BEQ:
        case Operation::JAL:
            /* result is the next PC; a not-taken BEQ gives pc + 4 */
            if (result % 4 != 0) {
                return fault(pc, CpuError::MisalignedAddress);
            }

            if (instr.operation == Operation::JAL) {
                machine->cpu.set_register(instr.rd.idx, pc + 4);
            }

            next_pc = result;
            break;
    }

    machine->cpu.set_pc(next_pc);
    return {StepStatus::Retired, pc, CpuError::NoError};
}

StepResult functional_run(Machine *machine, u64 max_instructions)
{
    for (u64 i = 0; i < max_instructions; i++) {
        StepResult result = functional_step(machine);

        if (result.status != StepStatus::Retired) {
            return result;
        }
    }

    /* stop before executing the next instruction, even if it is EOP */
    return {StepStatus::Limit, machine->cpu.get_pc(), CpuError::NoError};
}
