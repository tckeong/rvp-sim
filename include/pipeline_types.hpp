#ifndef PIPELINE_TYPES_H
#define PIPELINE_TYPES_H

#include <array>

#include "common.hpp"
#include "instruction.hpp"

#define PIPELINE_STAGE_COUNT    5
#define PIPELINE_REGISTER_COUNT 5

/*
 * IF  : instruction fetch
 * ID  : instruction decode
 * EXE : operation execution
 * MEM : memory access, branch update happens here
 * WB  : register write back
 */

enum class PipelineStage { IF = 0, ID, EXE, MEM, WB };
enum class PipelineState { Running, Ended, Fault };
enum class PregSlot { Current, Next };

struct PipelinePayload {
    PipelineState state;
    Instruction   instr;
    u32           value;

    PipelinePayload()
        : state(PipelineState::Running),
          instr(),
          value(0) {};

    PipelinePayload(PipelineState state)
        : state(state),
          instr(),
          value(0) {};

    PipelinePayload(PipelineState state, u32 value)
        : state(state),
          instr(),
          value(value) {};

    PipelinePayload(PipelineState state, Instruction instr, u32 value)
        : state(state),
          instr(instr),
          value(value) {};

    bool is_end() const { return state == PipelineState::Ended || state == PipelineState::Fault; }
    u32  rd_value() const { return instr.operation == Operation::JAL ? instr.pc + 4 : value; }

    /*
     * Check if the instruction writes to a register 
     * And if the destination register matches the given register index
     */
    bool is_writes_register(u32 reg) const
    {
        return reg != 0 && instr.is_writes_register() && instr.rd.idx == reg;
    }

    std::string to_string() const;
};

class PipelineRegisters
{
public:
    PipelineRegisters()
        : current{PipelinePayload()},
          next{PipelinePayload()} {};

    PipelinePayload get_payload(PipelineStage stage, PregSlot slot) const;
    void            set_payload(PipelineStage stage, PregSlot slot, PipelinePayload payload);

    void flush();
    void reset();

private:
    /*
     * current stored the pipeline result to process for this stage
     * next store the pipeline result to pass to next stage
     */
    std::array<PipelinePayload, PIPELINE_STAGE_COUNT> current;
    std::array<PipelinePayload, PIPELINE_STAGE_COUNT> next;
};

#endif /* PIPELINE_TYPES_H */
