#include "pipeline_types.h"

static pipeline_result_t pipeline_result_init(void) {
    pipeline_result_t pipeline_result = {
        .result    = 0,
        .operation = {.instruction = NOP, .operand_1 = 0, .operand_2 = 0, .operand_3 = 0},
        .state     = PSTATE_RUN};

    return pipeline_result;
}

pipeline_register_t pipeline_register_init(void) {
    pipeline_register_t pipeline_register;

    for (int i = 0; i < PIPELINE_STAGE_COUNT; i++) {
        pipeline_register.pipeline_result[i] = pipeline_result_init();
    }

    return pipeline_register;
}

pipeline_result_t get_pipeline_result(pipeline_register_t *pipeline_register,
                                      pipeline_stage_t     pipeline_stage) {
    return pipeline_register->pipeline_result[pipeline_stage];
}

void set_pipeline_result(pipeline_register_t *pipeline_register, pipeline_stage_t pipeline_stage,
                         pipeline_result_t pipeline_result) {
    pipeline_register->pipeline_result[pipeline_stage] = pipeline_result;
}
