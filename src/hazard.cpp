#include "hazard.hpp"

#include "machine.hpp"
#include "pipeline_types.hpp"

u32 read_register(Machine *machine, u32 reg)
{
    /* WB writes this register in the same falling edge, possibly after ID runs */
    auto wb_payload = machine->cpu.get_preg_WB(PregSlot::Current);
    if (wb_payload.writes_register(reg)) {
        return wb_payload.rd_value();
    }

    return machine->cpu.get_register(reg).value_or(0);
}

u32 forward_operand(Machine *machine, const RegisterStatus &rs)
{
    auto mem_payload = machine->cpu.get_preg_MEM(PregSlot::Current);
    if (mem_payload.writes_register(rs.idx)) {
        return mem_payload.rd_value();
    }

    auto wb_payload = machine->cpu.get_preg_WB(PregSlot::Current);
    if (wb_payload.writes_register(rs.idx)) {
        return wb_payload.rd_value();
    }

    return rs.value;
}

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
