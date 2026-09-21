#ifndef CPU_H
#define CPU_H

#include "common.h"
#include "cpu_error.h"
#include "pipeline_types.h"

#define REGISTER_COUNT 32

typedef struct {
    u32                 registers[REGISTER_COUNT];
    u32                 pc;
    pipeline_register_t pipeline_register;
    cpu_error_t         cpu_error;
} cpu_t;

/* all callee saved pointer must be restored when return from function */
typedef enum {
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
} register_t;

cpu_t cpu_init();
void  cpu_error_set(cpu_t *cpu, cpu_error_t cpu_error);

u32  register_get_value(cpu_t *cpu, u32 reg);
void register_set_value(cpu_t *cpu, u32 reg, u32 value);

u32  pc_get_value(cpu_t *cpu);
void pc_increase(cpu_t *cpu);
void pc_set_value(cpu_t *cpu, u32 address);

/* IF pipeline register */
pipeline_result_t pregister_get_IF(cpu_t *cpu, pipeline_reg_stage_t preg_stage);
void              pregister_set_IF(cpu_t *cpu, pipeline_reg_stage_t preg_stage,
                                   pipeline_result_t pipeline_result);

/* ID pipeline register */
pipeline_result_t pregister_get_ID(cpu_t *cpu, pipeline_reg_stage_t preg_stage);
void              pregister_set_ID(cpu_t *cpu, pipeline_reg_stage_t preg_stage,
                                   pipeline_result_t pipeline_result);

/* EXE pipeline register */
pipeline_result_t pregister_get_EXE(cpu_t *cpu, pipeline_reg_stage_t preg_stage);
void              pregister_set_EXE(cpu_t *cpu, pipeline_reg_stage_t preg_stage,
                                    pipeline_result_t pipeline_result);

/* MEM pipeline register */
pipeline_result_t pregister_get_MEM(cpu_t *cpu, pipeline_reg_stage_t preg_stage);
void              pregister_set_MEM(cpu_t *cpu, pipeline_reg_stage_t preg_stage,
                                    pipeline_result_t pipeline_result);

/* WB pipeline register */
pipeline_result_t pregister_get_WB(cpu_t *cpu, pipeline_reg_stage_t preg_stage);
void              pregister_set_WB(cpu_t *cpu, pipeline_reg_stage_t preg_stage,
                                   pipeline_result_t pipeline_result);

#endif /* CPU_H */
