#ifndef PIPELINE_TYPES_H
#define PIPELINE_TYPES_H

#include "common.h"
#include "instruction.h"

/*
 * Only need registers for:
 * IF / ID
 * ID / EXE
 * EXE / MEM
 * MEM / WB
 */
#define PIPELINE_STAGE_COUNT    5
#define PIPELINE_REGISTER_COUNT 5

/*
 * IF  : instruction fetch
 * ID  : instruction decode
 * EXE : operation execution
 * MEM : memory access, branch update happens here
 * WB  : register write back
 */

typedef enum { IF = 0, ID, EXE, MEM, WB } pipeline_stage_t;
typedef enum { PSTATE_RUN, PSTATE_END, PSTATE_FAULT } pipeline_state_t;
typedef enum { PREG_CURRENT, PREG_NEXT } pipeline_reg_stage_t;

typedef struct {
    pipeline_state_t      state;
    decoded_instruction_t dinstr;
    u32                   result;
} pipeline_result_t;

typedef struct {
    /*
     * current stored the pipeline result to process for this stage
     * next store the pipeline result to pass to next stage
     */
    pipeline_result_t current[PIPELINE_STAGE_COUNT];
    pipeline_result_t next[PIPELINE_STAGE_COUNT];
} pipeline_register_t;

pipeline_register_t pipeline_register_init(void);
pipeline_result_t   pipeline_get_result(pipeline_register_t *pipeline_register,
                                        pipeline_stage_t     pipeline_stage,
                                        pipeline_reg_stage_t preg_stage);
void pipeline_set_result(pipeline_register_t *pipeline_register, pipeline_stage_t pipeline_stage,
                         pipeline_reg_stage_t preg_stage, pipeline_result_t pipeline_result);

#endif /* PIPELINE_TYPES_H */
