#include "hazard.hpp"

#include "machine.hpp"
#include "pipeline_types.hpp"

/*
 * Read the value of a register, considering potential forwarding from previous stages.
 * Forward from WB stage if the instruction in WB writes to the same register.
 */
u32 read_register(Machine *machine, u32 reg)
{
    /* WB writes this register in the same falling edge, possibly after ID runs */
    auto wb_payload = machine->cpu.get_preg_WB(PregSlot::Current);
    if (wb_payload.is_writes_register(reg)) {
        return wb_payload.rd_value();
    }

    return machine->cpu.get_register(reg).value_or(0);
}

/*
 * Forward the value of an operand, considering potential forwarding from previous stages.
 * Forward from MEM stage if the instruction in MEM writes to the same register.
 * Forward from WB stage if the instruction in WB writes to the same register.
 * CHECK MEM stage first
 */
u32 forward_operand(Machine *machine, const RegisterStatus &rs)
{
    auto mem_payload = machine->cpu.get_preg_MEM(PregSlot::Current);
    if (mem_payload.is_writes_register(rs.idx)) {
        return mem_payload.rd_value();
    }

    auto wb_payload = machine->cpu.get_preg_WB(PregSlot::Current);
    if (wb_payload.is_writes_register(rs.idx)) {
        return wb_payload.rd_value();
    }

    return rs.value;
}

/*
 * Check for a load-use hazard: the instruction in ID reads the register that a LW in EXE will write.
 * The loaded value is only available after MEM, too late to forward to the next instruction.
 * If true, fetch holds the PC and IF next, and decode sends a bubble to EXE (stall for 1 cycle).
 */
bool load_stall(Machine *machine)
{
    Instruction exe_instr = machine->cpu.get_preg_EXE(PregSlot::Current).instr;
    if (exe_instr.operation != Operation::LW || exe_instr.rd.idx == 0) {
        return false;
    }

    /* ID current still holds raw bits; parse them only for the register numbers */
    Instruction id_instr(machine->cpu.get_preg_ID(PregSlot::Current).value);

    // operand from load instruction in EXE stage is not ready yet, stall the pipeline
    return exe_instr.rd.idx == id_instr.rs1.idx || exe_instr.rd.idx == id_instr.rs2.idx;
}
