#include "pipeline_types.hpp"

#include <format>

PipelinePayload PipelineRegisters::get_payload(PipelineStage stage, PregSlot slot) const
{
    size_t stage_idx = static_cast<size_t>(stage);

    if (slot == PregSlot::Current) {
        return current[stage_idx];
    }

    return next[stage_idx];
}

void PipelineRegisters::set_payload(PipelineStage stage, PregSlot slot, PipelinePayload payload)
{
    size_t stage_idx = static_cast<size_t>(stage);

    if (slot == PregSlot::Current) {
        current[stage_idx] = payload;
    } else {
        next[stage_idx] = payload;
    }
}

void PipelineRegisters::flush()
{
    for (size_t i = 0; i < PIPELINE_STAGE_COUNT; ++i) {
        if (i == static_cast<size_t>(PipelineStage::MEM)) {
            // reserve the MEM stage pipeline register
            continue;
        }

        current[i] = PipelinePayload();
        next[i]    = PipelinePayload();
    }
}

void PipelineRegisters::reset()
{
    for (size_t i = 0; i < PIPELINE_STAGE_COUNT; ++i) {
        current[i] = PipelinePayload();
        next[i]    = PipelinePayload();
    }
}

std::string PipelinePayload::to_string() const
{
    std::string state_str;
    switch (state) {
        case PipelineState::Running:
            state_str = "Running";
            break;
        case PipelineState::Ended:
            state_str = "Ended";
            break;
        case PipelineState::Fault:
            state_str = "Fault";
            break;
        default:
            state_str = "UNKNOWN";
            break;
    }

    return std::format("PipelinePayload(state: {}, instr: {}, value: {})", state_str,
                       instr.to_string(), value);
}
