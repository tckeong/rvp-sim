#include "instruction.hpp"
#include <string>

/*
 *  31       25 24    20 19    15 14    12 11     7 6         0
 *  +----------+--------+--------+--------+--------+-----------+
 *  |  funct7  |  rs2   |  rs1   | funct3 |   rd   |  opcode   |
 *  +----------+--------+--------+--------+--------+-----------+
 *
 *
 *  31                20 19    15 14    12 11     7 6         0
 *  +----------+--------+--------+--------+--------+-----------+
 *  |      immediate    |  rs1   | funct3 |   rd   |  opcode   |
 *  +----------+--------+--------+--------+--------+-----------+
 *
 *
 *  opcode : 7 bits, 0x7F
 *  rd     : 5 bits, 0x1F
 *  funct3 : 3 bits, 0x7
 *  rs1    : 5 bits, 0x1F
 *  rs2    : 5 bits, 0x1F
 *  funct7 : 7 bits, 0x7F
 */

InstrFormat::InstrFormat(u32 opcode)
{
    switch (opcode) {
        case 0x33:
            value = R_type;
            break;
        case 0x13:
        case 0x03:
            value = I_type;
            break;
        case 0x23:
            value = S_type;
            break;
        case 0x63:
            value = B_type;
            break;
        case 0x6F:
            value = J_type;
            break;
        default:
            value = Unknown;
            break;
    }
}

/* sign-extend the low `bits` bits of value to 32 bits */
static u32 sign_extend(u32 value, u32 bits)
{
    u32 sign = 1u << (bits - 1);
    return (value ^ sign) - sign;
}

/* fill in the given Instruction ptr */
/* https://docs.riscv.org/reference/isa/v20260120/unpriv/rv-32-64g.html */
static void parse_instruction(u32 instr_bytes, const InstrFormat &instr_format, Instruction *instr)
{
    u32 rd  = (instr_bytes >> 7) & 0x1F;
    u32 rs1 = (instr_bytes >> 15) & 0x1F;
    u32 rs2 = (instr_bytes >> 20) & 0x1F;

    u32 imm;
    u32 imm1;
    u32 imm2;
    u32 imm3;
    u32 imm4;

    switch (instr_format) {
        case InstrFormat::R_type: {
            instr->rd.idx  = rd;
            instr->rs1.idx = rs1;
            instr->rs2.idx = rs2;

            break;
        }

        case InstrFormat::I_type: {
            imm = (instr_bytes >> 20) & 0xFFF;

            instr->rd.idx  = rd;
            instr->rs1.idx = rs1;
            instr->imm     = sign_extend(imm, 12);

            break;
        }

        case InstrFormat::S_type: {
            imm1 = (instr_bytes >> 7) & 0x1F;
            imm2 = (instr_bytes >> 25) & 0x7F;
            imm  = (imm2 << 5) | imm1;

            instr->rs1.idx = rs1;
            instr->rs2.idx = rs2;
            instr->imm     = sign_extend(imm, 12);

            break;
        }

        case InstrFormat::B_type: {
            imm1 = (instr_bytes >> 8) & 0x0F;
            imm2 = (instr_bytes >> 25) & 0x3F;
            imm3 = (instr_bytes >> 7) & 0x01;
            imm4 = (instr_bytes >> 31) & 0x01;
            imm  = (imm1 << 1) | (imm2 << 5) | (imm3 << 11) | (imm4 << 12);

            instr->rs1.idx = rs1;
            instr->rs2.idx = rs2;
            instr->imm     = sign_extend(imm, 13);

            break;
        }

        case InstrFormat::U_type: {
            imm1 = (instr_bytes >> 12) & 0xFFFFF;
            imm  = (imm1 << 12);

            instr->rd.idx = rd;
            instr->imm    = imm;

            break;
        }

        case InstrFormat::J_type: {
            imm1 = (instr_bytes >> 21) & 0x3FF;
            imm2 = (instr_bytes >> 20) & 0x01;
            imm3 = (instr_bytes >> 12) & 0xFF;
            imm4 = (instr_bytes >> 31) & 0x01;
            imm  = (imm1 << 1) | (imm2 << 11) | (imm3 << 12) | (imm4 << 20);

            instr->rd.idx = rd;
            instr->imm    = sign_extend(imm, 21);

            break;
        }

        default:
            break;
    }
}

Operation::Operation(u32 opcode, u32 funct3, u32 funct7)
{
    value = NOP;

    switch (opcode) {
        case 0x00:
            if (funct3 == 0x0 && funct7 == 0x7F) {
                value = EOP;
            }
            break;

        case 0x33:
            if (funct3 == 0x0 && funct7 == 0x0) {
                value = ADD;
            }
            break;

        case 0x13:
            if (funct3 == 0x0) {
                value = ADDI;
            }
            break;

        case 0x03:
            if (funct3 == 0x2) {
                value = LW;
            }
            break;

        case 0x23:
            if (funct3 == 0x2) {
                value = SW;
            }
            break;

        case 0x63:
            if (funct3 == 0x0) {
                value = BEQ;
            }
            break;

        case 0x6F:
            value = JAL;
            break;

        default:
            break;
    }
}

std::string Operation::to_string() const
{
    switch (value) {
        case EOP:
            return "EOP (End Of Program)";
        case NOP:
            return "NOP (No operation)";
        case ADD:
            return "ADD";
        case ADDI:
            return "ADDI (Add Immediate)";
        case LW:
            return "LW (Load Word)";
        case SW:
            return "SW (Store Word)";
        case BEQ:
            return "BEQ (Branch EQual)";
        case JAL:
            return "JAL (Jump And Link)";
        default:
            break;
    }

    return "";
}

bool Operation::is_branch() const
{
    switch (value) {
        case BEQ:
        case JAL:
            return true;
        default:
            break;
    }

    return false;
}

bool Operation::is_mem_access() const
{
    switch (value) {
        case LW:
        case SW:
            return true;
        default:
            break;
    }

    return false;
}

bool Operation::is_writes_register() const
{
    switch (value) {
        case ADD:
        case ADDI:
        case LW:
        case JAL:
            return true;
        default:
            break;
    }

    return false;
}

Instruction::Instruction(u32 instr_bytes)
{
    u32 opcode = instr_bytes & 0x7F;
    u32 funct3 = (instr_bytes >> 12) & 0x07;
    u32 funct7 = (instr_bytes >> 25) & 0x7F;

    InstrFormat instr_format(opcode);
    Operation   operation(opcode, funct3, funct7);

    this->operation = std::move(operation);
    parse_instruction(instr_bytes, instr_format, this);
}

bool Instruction::is_branch() const { return this->operation.is_branch(); }

bool Instruction::is_mem_access() const { return this->operation.is_mem_access(); }

bool Instruction::is_writes_register() const { return this->operation.is_writes_register(); }

std::string Instruction::to_string() const
{
    std::string result = this->operation.to_string();

    result += " rd: " + std::to_string(this->rd.idx) + " (" + std::to_string(this->rd.value) + ")";
    result +=
        " rs1: " + std::to_string(this->rs1.idx) + " (" + std::to_string(this->rs1.value) + ")";
    result +=
        " rs2: " + std::to_string(this->rs2.idx) + " (" + std::to_string(this->rs2.value) + ")";
    result += " imm: " + std::to_string(this->imm);
    result += " pc: " + std::to_string(this->pc);

    return result;
}