#ifndef CPU_H
#define CPU_H

#include <array>

#include "common.hpp"
#include "cpu_error.hpp"
#include "pipeline_types.hpp"

#define REGISTER_COUNT 32

enum class RiscvRegister;

class Cpu
{
public:
    Cpu()
        : registers{0},
          pc(0),
          pipeline_registers(),
          error(CpuError::NoError) {};
    void        set_error(CpuError error);
    std::string error_message();

    u32 get_register(u32 reg);
    u32 get_register(RiscvRegister reg);

    void set_register(u32 reg, u32 value);
    void set_register(RiscvRegister reg, u32 value);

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

private:
    std::array<u32, REGISTER_COUNT> registers;
    u32                             pc;
    PipelineRegisters               pipeline_registers;
    CpuError                        error;
};

/* all callee saved pointer must be restored when return from function */
enum class RiscvRegister {
    /* zero: always 0, writes are discarded */
    X0 = 0,

    /* ra: return address after function call */
    X1,

    /* sp: stack pointer */
    X2,

    /* gp: global base pointer */
    X3,

    /* tp: thread pointer */
    X4,

    /* t0: temporary */
    X5,

    /* t1: temporary */
    X6,

    /* t2: temporary */
    X7,

    /* s0/fp: callee saved pointer; frame pointer */
    X8,

    /* s1: callee saved pointer */
    X9,

    /* a0: argument 1 / return value 1 */
    X10,

    /* a1: argument 2 / return value 2 */
    X11,

    /* a2: argument 3 */
    X12,

    /* a3: argument 4 */
    X13,

    /* a4: argument 5 */
    X14,

    /* a5: argument 6 */
    X15,

    /* a6: argument 7 */
    X16,

    /* a7: argument 8 */
    X17,

    /* s2: callee saved pointer */
    X18,

    /* s3: callee saved pointer */
    X19,

    /* s4: callee saved pointer */
    X20,

    /* s5: callee saved pointer */
    X21,

    /* s6: callee saved pointer */
    X22,

    /* s7: callee saved pointer */
    X23,

    /* s8: callee saved pointer */
    X24,

    /* s9: callee saved pointer */
    X25,

    /* s10: callee saved pointer */
    X26,

    /* s11: callee saved pointer */
    X27,

    /* t3: temporary */
    X28,

    /* t4: temporary */
    X29,

    /* t5: temporary */
    X30,

    /* t6: temporary */
    X31
};

#endif /* CPU_H */
