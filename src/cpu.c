#include "cpu.h"
#include "pipeline_types.h"

cpu_t cpu_init() {
    cpu_t cpu = {.pc = 0, .pipeline_register = pipeline_register_init(), .cpu_error = NO_ERROR};
    mem_init(cpu.registers, REGISTER_COUNT * sizeof(u32));

    return cpu;
}

void cpu_error_set(cpu_t *cpu, cpu_error_t cpu_error) { cpu->cpu_error = cpu_error; }

u32 register_get_value(cpu_t *cpu, u32 reg) {
    if (reg >= REGISTER_COUNT) {
        return 0;
    }

    return cpu->registers[reg];
}

void register_set_value(cpu_t *cpu, u32 reg, u32 value) {
    if (reg == X0 || reg >= REGISTER_COUNT) {
        return;
    }

    cpu->registers[reg] = value;
}

inline u32 pc_get_value(cpu_t *cpu) { return cpu->pc; }

/* pc = pc + 4 */
inline void pc_increase(cpu_t *cpu) { cpu->pc += 4; }

void pc_set_value(cpu_t *cpu, u32 address) {
    if (address % 4) {
        return;
    }

    cpu->pc = address;
}

pipeline_result_t pregister_get_IF(cpu_t *cpu, pipeline_reg_stage_t preg_stage) {
    return pipeline_get_result(&cpu->pipeline_register, IF, preg_stage);
}

void pregister_set_IF(cpu_t *cpu, pipeline_reg_stage_t preg_stage,
                      pipeline_result_t pipeline_result) {
    pipeline_set_result(&cpu->pipeline_register, IF, preg_stage, pipeline_result);
}

pipeline_result_t pregister_get_ID(cpu_t *cpu, pipeline_reg_stage_t preg_stage) {
    return pipeline_get_result(&cpu->pipeline_register, ID, preg_stage);
}

void pregister_set_ID(cpu_t *cpu, pipeline_reg_stage_t preg_stage,
                      pipeline_result_t pipeline_result) {
    pipeline_set_result(&cpu->pipeline_register, ID, preg_stage, pipeline_result);
}

pipeline_result_t pregister_get_EXE(cpu_t *cpu, pipeline_reg_stage_t preg_stage) {
    return pipeline_get_result(&cpu->pipeline_register, EXE, preg_stage);
}

void pregister_set_EXE(cpu_t *cpu, pipeline_reg_stage_t preg_stage,
                       pipeline_result_t pipeline_result) {
    pipeline_set_result(&cpu->pipeline_register, EXE, preg_stage, pipeline_result);
}

pipeline_result_t pregister_get_MEM(cpu_t *cpu, pipeline_reg_stage_t preg_stage) {
    return pipeline_get_result(&cpu->pipeline_register, MEM, preg_stage);
}

void pregister_set_MEM(cpu_t *cpu, pipeline_reg_stage_t preg_stage,
                       pipeline_result_t pipeline_result) {
    pipeline_set_result(&cpu->pipeline_register, MEM, preg_stage, pipeline_result);
}

pipeline_result_t pregister_get_WB(cpu_t *cpu, pipeline_reg_stage_t preg_stage) {
    return pipeline_get_result(&cpu->pipeline_register, WB, preg_stage);
}

void pregister_set_WB(cpu_t *cpu, pipeline_reg_stage_t preg_stage,
                      pipeline_result_t pipeline_result) {
    pipeline_set_result(&cpu->pipeline_register, WB, preg_stage, pipeline_result);
}
