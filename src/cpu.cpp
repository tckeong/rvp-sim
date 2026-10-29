#include "cpu.hpp"
#include "pipeline_types.hpp"

void        Cpu::set_error(CpuError error) { this->error = error; }
std::string Cpu::error_message() { return this->error.to_string(); }

u32 Cpu::get_register(u32 reg)
{
    if (reg >= REGISTER_COUNT) {
        return 0;
    }

    return this->registers[reg];
}

u32 Cpu::get_register(RiscvRegister reg) { return this->get_register(static_cast<u32>(reg)); }

void Cpu::set_register(u32 reg, u32 value)
{
    if (reg == static_cast<u32>(RiscvRegister::X0) || reg >= REGISTER_COUNT) {
        return;
    }

    this->registers[reg] = value;
}

void Cpu::set_register(RiscvRegister reg, u32 value)
{
    this->set_register(static_cast<u32>(reg), value);
}

void Cpu::set_pc(u32 address)
{
    if (address % 4) {
        return;
    }

    this->pc = address;
}

PipelinePayload Cpu::get_preg_IF(PregSlot slot)
{
    return pipeline_registers.get_payload(PipelineStage::IF, slot);
}

void Cpu::set_preg_IF(PregSlot slot, PipelinePayload payload)
{
    return pipeline_registers.set_payload(PipelineStage::IF, slot, payload);
}

PipelinePayload Cpu::get_preg_ID(PregSlot slot)
{
    return pipeline_registers.get_payload(PipelineStage::ID, slot);
}

void Cpu::set_preg_ID(PregSlot slot, PipelinePayload payload)
{
    return pipeline_registers.set_payload(PipelineStage::ID, slot, payload);
}

PipelinePayload Cpu::get_preg_EXE(PregSlot slot)
{
    return pipeline_registers.get_payload(PipelineStage::EXE, slot);
}

void Cpu::set_preg_EXE(PregSlot slot, PipelinePayload payload)
{
    return pipeline_registers.set_payload(PipelineStage::EXE, slot, payload);
}

PipelinePayload Cpu::get_preg_MEM(PregSlot slot)
{
    return pipeline_registers.get_payload(PipelineStage::MEM, slot);
}

void Cpu::set_preg_MEM(PregSlot slot, PipelinePayload payload)
{
    return pipeline_registers.set_payload(PipelineStage::MEM, slot, payload);
}

PipelinePayload Cpu::get_preg_WB(PregSlot slot)
{
    return pipeline_registers.get_payload(PipelineStage::WB, slot);
}

void Cpu::set_preg_WB(PregSlot slot, PipelinePayload payload)
{
    return pipeline_registers.set_payload(PipelineStage::WB, slot, payload);
}
