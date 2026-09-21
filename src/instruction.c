#include "instruction.h"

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

static instruction_t get_instruction_type(u32 opcode) {
    switch (opcode) {
        case 0x33:
            return R_TYPE;
        case 0x13:
        case 0x03:
            return I_TYPE;
        case 0x23:
            return S_TYPE;
        case 0x63:
            return B_TYPE;
        case 0x6F:
            return J_TYPE;
        default:
            break;
    }

    return UNKNOWN_TYPE;
}

/* fill in the given decoded_instruction_t ptr */
/* https://docs.riscv.org/reference/isa/v20260120/unpriv/rv-32-64g.html */
static void parse_instruction(u32 asm_instr, instruction_t instr_type,
                              decoded_instruction_t *dinstr) {
    u32 rd  = (asm_instr >> 7) & 0x1F;
    u32 rs1 = (asm_instr >> 15) & 0x1F;
    u32 rs2 = (asm_instr >> 20) & 0x1F;

    u32 imm;
    u32 imm1;
    u32 imm2;
    u32 imm3;
    u32 imm4;

    switch (instr_type) {
        case R_TYPE:
            dinstr->rd  = rd;
            dinstr->rs1 = rs1;
            dinstr->rs2 = rs2;

            break;
        case I_TYPE:
            imm = (asm_instr >> 20) & 0xFFF;

            dinstr->rd  = rd;
            dinstr->rs1 = rs1;
            dinstr->imm = imm;

            break;
        case S_TYPE:
            imm1 = (asm_instr >> 7) & 0x1F;
            imm2 = (asm_instr >> 25) & 0x7F;
            imm  = (imm2 << 5) | imm1;

            dinstr->rs1 = rs1;
            dinstr->rs2 = rs2;
            dinstr->imm = imm;

            break;
        case B_TYPE:
            imm1 = (asm_instr >> 8) & 0x0F;
            imm2 = (asm_instr >> 25) & 0x3F;
            imm3 = (asm_instr >> 7) & 0x01;
            imm4 = (asm_instr >> 31) & 0x01;
            imm  = (imm1 << 1) | (imm2 << 5) | (imm3 << 11) | (imm4 << 12);

            dinstr->rs1 = rs1;
            dinstr->rs2 = rs2;
            dinstr->imm = imm;

            break;
        case U_TYPE:
            imm1 = (asm_instr >> 12) & 0xFFFFF;
            imm  = (imm1 << 12);

            dinstr->rd  = rd;
            dinstr->imm = imm;

            break;
        case J_TYPE:
            imm1 = (asm_instr >> 21) & 0x3FF;
            imm2 = (asm_instr >> 20) & 0x01;
            imm3 = (asm_instr >> 12) & 0xFF;
            imm4 = (asm_instr >> 31) & 0x01;
            imm  = (imm1 << 1) | (imm2 << 11) | (imm3 << 12) | (imm4 << 20);

            dinstr->rd  = rd;
            dinstr->imm = imm;

            break;
        default:
            break;
    }
}

static operation_t get_operation(u32 opcode, u32 funct3, u32 funct7) {
    switch (opcode) {
        case 0x33:
            if (funct3 == 0x0 && funct7 == 0x0) {
                return ADD;
            }
            break;
        case 0x13:
            if (funct3 == 0x0) {
                return ADDI;
            }
            break;
        case 0x03:
            if (funct3 == 0x2) {
                return LW;
            }
            break;
        case 0x23:
            if (funct3 == 0x2) {
                return SW;
            }
            break;
        case 0x63:
            if (funct3 == 0x0) {
                return BEQ;
            }
            break;
        case 0x6F:
            return JAL;
        default:
            break;
    }

    return NOP;
}

decoded_instruction_t instruction_decode(u32 asm_instr) {
    decoded_instruction_t dinstr;

    u32 opcode = asm_instr & 0x7F;
    u32 funct3 = (asm_instr >> 12) & 0x07;
    u32 funct7 = (asm_instr >> 25) & 0x7F;

    instruction_t instr_type = get_instruction_type(opcode);

    dinstr.operation = get_operation(opcode, funct3, funct7);
    parse_instruction(asm_instr, instr_type, &dinstr);

    return dinstr;
}

char *instruction_operation_str(operation_t operation) {
    switch (operation) {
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

bool instruction_is_branch(decoded_instruction_t dinstr) {
    switch (dinstr.operation) {
        case BEQ:
        case JAL:
            return true;
        default:
            break;
    }

    return false;
}

bool instruction_is_mem_access(decoded_instruction_t dinstr) {
    switch (dinstr.operation) {
        case SW:
        case LW:
            return true;
        default:
            break;
    }

    return false;
}
