#ifndef CPU_H
#define CPU_H

#include <array>
#include <optional>
#include <cstdlib>
#include <ctime>

#include "common.hpp"
#include "cpu_error.hpp"
#include "pipeline_types.hpp"
#include "riscv_register.hpp"
#include "types.hpp"

#define REGISTER_COUNT 32

class Cpu
{
public:
    Cpu()
        : registers{RiscvRegister()},
          pc(0),
          pipeline_registers(),
          error(CpuError::NoError)
    {
        std::srand(std::time(nullptr));
    };

    void        set_error(CpuError error);
    std::string error_message();

    std::optional<u32> get_register(u32 reg);
    std::optional<u32> get_register(RiscvRegisterName reg_name);

    void set_register(u32 reg, u32 value);
    void set_register(RiscvRegisterName reg_name, u32 value);

    inline u32  get_pc() const { return this->pc; }
    inline void advance_pc() { this->pc += 4; }
    void        set_pc(u32 address);

    /* IF pipeline register */
    PipelinePayload get_preg_IF(PregSlot slot);
    void            set_preg_IF(PregSlot slot, PipelinePayload payload);

    /* ID pipeline register */
    PipelinePayload get_preg_ID(PregSlot slot);
    void            set_preg_ID(PregSlot slot, PipelinePayload payload);

    /* EXE pipeline register */
    PipelinePayload get_preg_EXE(PregSlot slot);
    void            set_preg_EXE(PregSlot slot, PipelinePayload payload);

    /* MEM pipeline register */
    PipelinePayload get_preg_MEM(PregSlot slot);
    void            set_preg_MEM(PregSlot slot, PipelinePayload payload);

    /* WB pipeline register */
    PipelinePayload get_preg_WB(PregSlot slot);
    void            set_preg_WB(PregSlot slot, PipelinePayload payload);

    void flush_pipeline_registers();

private:
    std::array<RiscvRegister, REGISTER_COUNT> registers;
    u32                                       pc;
    PipelineRegisters                         pipeline_registers;
    CpuError                                  error;
};

#endif /* CPU_H */
