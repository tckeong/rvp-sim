#include "pipeline_types.h"

static pipeline_result_t pipeline_result_init(void) {
    pipeline_result_t pipeline_result = {
        .result = 0, .dinstr = dinstr_default_value, .state = PSTATE_RUN};

    return pipeline_result;
}

pipeline_register_t pipeline_register_init(void) {
    pipeline_register_t pipeline_register;

    for (int i = 0; i < PIPELINE_REGISTER_COUNT; i++) {
        pipeline_register.current[i] = pipeline_result_init();
        pipeline_register.next[i]    = pipeline_result_init();
    }

    return pipeline_register;
}

pipeline_result_t pipeline_get_result(pipeline_register_t *pipeline_register,
                                      pipeline_stage_t     pipeline_stage,
                                      pipeline_reg_stage_t preg_stage) {
    if (preg_stage == PREG_CURRENT) {
        return pipeline_register->current[pipeline_stage];
    }

    return pipeline_register->next[pipeline_stage];
}

void pipeline_set_result(pipeline_register_t *pipeline_register, pipeline_stage_t pipeline_stage,
                         pipeline_reg_stage_t preg_stage, pipeline_result_t pipeline_result) {
    if (preg_stage == PREG_CURRENT) {
        pipeline_register->current[pipeline_stage] = pipeline_result;
    }

    pipeline_register->next[pipeline_stage] = pipeline_result;
}
