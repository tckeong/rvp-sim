#ifndef INSTRUCTION_H
#define INSTRUCTION_H

#include "common.h"

typedef enum {
    /* nop */
    NOP,

    /* add dest_reg, src_reg1, src_reg2 */
    /* add operand_1, operand_2, operand_3 */
    ADD,

    /* addi dest_reg, src_reg, immediate */
    /* addi operand_1, operand_2, operand_3 */
    ADDI,

    /* lw dest_reg, immediate(src_reg) */
    /* src_reg stored the address */
    /* lw operand_1, operand_3(operand_2) */
    LW,

    /* sw src_reg, immediate(dest_reg) */
    /* dest_reg stored the address */
    /* sw operand_1, operand_3(operand_2) */
    SW,

    /* beq src_reg1, src_reg2, address */
    /* if src_reg1 == src_reg2, jump to address */
    /* beq operand_1, operand_2, operand_3 */
    BEQ,

    /* jal dest_reg, address */
    /* stored next instruction (pc + 4) to dest_reg, jump to address */
    /* jal operand_1, operand_2 */
    JAL
} instruction_t;

typedef struct {
    instruction_t instruction;
    u32           operand_1;
    u32           operand_2;
    u32           operand_3;
} operation_t;

#endif /* INSTRUCTION_H */
