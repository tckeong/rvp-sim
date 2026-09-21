#ifndef INSTRUCTION_H
#define INSTRUCTION_H

#include "common.h"

typedef enum {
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
    /* beq rd, rs1, imm */
    BEQ,

    /* jal dest_reg, address */
    /* stored next instruction (pc + 4) to dest_reg, jump to address */
    /* jal rd, imm */
    JAL
} operation_t;

typedef enum {
    R_TYPE,
    I_TYPE,
    S_TYPE,
    B_TYPE,
    U_TYPE,
    J_TYPE,

    UNKNOWN_TYPE
} instruction_t;

typedef struct {
    operation_t operation;
    u32         rd;
    u32         rs1;
    u32         rs2;
    u32         imm;
    u32         pc;
} decoded_instruction_t;

#define dinstr_default_value                                                                       \
    (decoded_instruction_t){.operation = NOP, .rd = 0, .rs1 = 0, .rs2 = 0, .imm = 0, .pc = 0}

decoded_instruction_t instruction_decode(u32 asm_instr);

char *instruction_operation_str(operation_t operation);
bool  instruction_is_branch(decoded_instruction_t dinstr);
bool  instruction_is_mem_access(decoded_instruction_t dinstr);

#endif /* INSTRUCTION_H */
