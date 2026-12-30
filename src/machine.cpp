#include "machine.hpp"
#include "pipeline.hpp"

#include <print>

std::string MachineState::to_string() const
{
    switch (value) {
        case Running:
            return "Running";
        case Halted:
            return "Halted";
        default:
            return "UNKNOWN";
    }
}

MachineStatus Machine::set_memory(const std::vector<u8> &data, u32 start_addr)
{

    for (u32 i = 0; i < data.size(); i++) {
        auto mresult = memory.write_byte(start_addr + i, data[i]);

        if (mresult.status == MemStatus::Error) {
            return MachineStatus(MachineState::Halted, "Memory access error");
        }
    }

    return MachineStatus(MachineState::Running, "Memory initialized successfully");
}

/*
 * If addr = -1, EOP instruction will be set at the current PC
 */
MachineStatus Machine::set_eop_instruction(i32 addr)
{
    if (addr < 0) {
        addr = cpu.get_pc();
    }

    auto mresult = memory.write_byte(addr + 3, 0xFF);

    if (mresult.status == MemStatus::Error) {
        return MachineStatus(MachineState::Halted, "Memory access error");
    }

    return MachineStatus(MachineState::Running, "EOP instruction set successfully");
}

MachineStatus Machine::run()
{
    MachineStatus   result = set_eop_instruction();
    PipelinePayload pipeline_payload;

    while (1) {
        pipeline_payload = pipeline_tick(this);
        std::print("Payload: {}\n", pipeline_payload.to_string());

        if (pipeline_payload.is_end()) {
            break;
        }
    }

    result.message = cpu.error_message();
    return result;
}

void Machine::reset()
{
    cpu.reset();
    memory.reset();
    stats = PipelineStats();
}
