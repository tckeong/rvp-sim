#ifndef INSTRUCTION_H
#define INSTRUCTION_H

#include <string>

#include "common.hpp"

class Operation;
class InstrFormat;
struct Instruction;

class Operation
{
public:
    enum Kind {
        /* end of program terminator */
        EOP,

        /* nop */
        NOP,

        /* add dest_reg, src_reg1, src_reg2 */
        /* add rd, rs1, rs2 */
        ADD,

        /* addi dest_reg, src_reg, immediate */
        /* addi rd, rs1, imm */
        ADDI,

        /* lw dest_reg, immediate(src_reg) */
        /* src_reg stored the address */
        /* lw rd, imm(rs1) */
        LW,

        /* sw src_reg, immediate(dest_reg) */
        /* dest_reg stored the address */
        /* sw rs2, imm(rs1) */
        SW,

        /* beq src_reg1, src_reg2, address */
        /* if src_reg1 == src_reg2, jump to address */
        /* beq rs1, rs2, imm */
        BEQ,

        /* jal dest_reg, address */
        /* stored next instruction (pc + 4) to dest_reg, jump to address */
        /* jal rd, imm */
        JAL
    };

    Operation()
        : value(NOP) {};
    explicit Operation(Kind v)
        : value(v) {};
    Operation(u32 opcode, u32 funct3, u32 funct7);

    bool operator==(const Operation &other) const { return value == other.value; }
    bool operator!=(const Operation &other) const { return value != other.value; }

    constexpr operator Kind() const noexcept { return value; }

    std::string to_string() const;
    bool        is_branch() const;
    bool        is_mem_access() const;
    bool        is_writes_register() const;

private:
    Kind value;
};

class InstrFormat
{
public:
    enum Kind {
        R_type,
        I_type,
        S_type,
        B_type,
        U_type,
        J_type,

        Unknown
    };

    InstrFormat()
        : value(Unknown) {};
    InstrFormat(Kind v)
        : value(v) {};
    InstrFormat(u32 opcode);

    bool operator==(const InstrFormat &other) const { return value == other.value; }
    bool operator!=(const InstrFormat &other) const { return value != other.value; }

    constexpr operator Kind() const noexcept { return value; }

private:
    Kind value;
};

struct RegisterStatus {
    u32 idx;
    u32 value;

    RegisterStatus()
        : idx(0),
          value(0) {};
};

struct Instruction {
    Operation      operation;
    RegisterStatus rd;
    RegisterStatus rs1;
    RegisterStatus rs2;

    u32 imm = 0;
    u32 pc  = 0;

    Instruction()
        : operation(Operation::NOP),
          rd(),
          rs1(),
          rs2() {};
    Instruction(u32 instr_bytes);

    bool        is_branch() const;
    bool        is_mem_access() const;
    bool        is_writes_register() const;
    std::string to_string() const;

    static Instruction default_value() { return Instruction(); }
};

#endif /* INSTRUCTION_H */
