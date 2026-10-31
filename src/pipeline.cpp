#include "pipeline.hpp"

#include "pipeline_types.hpp"
#include "fetch.hpp"
#include "decode.hpp"
#include "execute.hpp"
#include "mem_access.hpp"
#include "writeback.hpp"

static PipelinePayload pipeline_rising_edge(Machine *machine)
{
    PipelinePayload payload;

    payload = fetch(machine, ClockPhase::RisingEdge);
    if (payload.state == PipelineState::Fault) {
        return payload;
    }

    payload = decode(machine, ClockPhase::RisingEdge);
    if (payload.state == PipelineState::Fault) {
        return payload;
    }

    payload = execute(machine, ClockPhase::RisingEdge);
    if (payload.state == PipelineState::Fault) {
        return payload;
    }

    payload = mem_access(machine, ClockPhase::RisingEdge);
    if (payload.state == PipelineState::Fault) {
        return payload;
    }

    payload = writeback(machine, ClockPhase::RisingEdge);
    if (payload.state == PipelineState::Fault) {
        return payload;
    }

    return payload;
}

static PipelinePayload pipeline_falling_edge(Machine *machine)
{
    PipelinePayload payload;

    payload = fetch(machine, ClockPhase::FallingEdge);
    if (payload.state == PipelineState::Fault) {
        return payload;
    }

    payload = decode(machine, ClockPhase::FallingEdge);
    if (payload.state == PipelineState::Fault) {
        return payload;
    }

    payload = execute(machine, ClockPhase::FallingEdge);
    if (payload.state == PipelineState::Fault) {
        return payload;
    }

    payload = mem_access(machine, ClockPhase::FallingEdge);
    if (payload.state == PipelineState::Fault) {
        return payload;
    }

    payload = writeback(machine, ClockPhase::FallingEdge);
    if (payload.state == PipelineState::Fault) {
        return payload;
    }

    return payload;
}

PipelinePayload pipeline_tick(Machine *machine)
{
    machine->stats.cycles++;

    auto payload = pipeline_rising_edge(machine);
    if (payload.state == PipelineState::Fault) {
        return payload;
    }

    payload = pipeline_falling_edge(machine);

    /* payload is the instruction leaving WB; bubbles are NOPs */
    if (payload.state == PipelineState::Running && payload.instr.operation != Operation::NOP) {
        machine->stats.retired++;
    }

    return payload;
}
