#include "cpu.hpp"
#include "pipeline_types.hpp"

#include <optional>

void        Cpu::set_error(CpuError error) { this->error = error; }
std::string Cpu::error_message() { return this->error.to_string(); }

std::optional<u32> Cpu::get_register(u32 reg) const
{
    if (reg >= REGISTER_COUNT) {
        return std::nullopt;
    }

    return this->registers[reg].get_value();
}

std::optional<u32> Cpu::get_register(RiscvRegisterName reg_name) const
{
    return this->get_register(static_cast<u32>(reg_name));
}

void Cpu::set_register(u32 reg, u32 value)
{
    if (reg == static_cast<u32>(RiscvRegisterName::X0) || reg >= REGISTER_COUNT) {
        return;
    }

    this->registers[reg].set_value(value);
}

void Cpu::set_register(RiscvRegisterName reg_name, u32 value)
{
    this->set_register(static_cast<u32>(reg_name), value);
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

void Cpu::flush_pipeline_registers() { this->pipeline_registers.flush(); }

void Cpu::reset()
{
    this->registers.fill(RiscvRegister());
    this->pc = 0;
    this->pipeline_registers.reset();
    this->error = CpuError::NoError;
}
