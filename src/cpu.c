#include "cpu.h"
#include "pipeline_types.h"

cpu_t cpu_init() {
    cpu_t cpu = {.pc = 0, .pipeline_register = pipeline_register_init(), .cpu_error = NO_ERROR};
    mem_init(cpu.registers, REGISTER_COUNT * sizeof(u32));

    return cpu;
}

u32 get_register_value(cpu_t *cpu, register_t reg) { return cpu->registers[reg]; }

void set_register_value(cpu_t *cpu, register_t reg, u32 value) {
    if (reg == X0) {
        return;
    }

    cpu->registers[reg] = value;
}

inline u32 get_pc_value(cpu_t *cpu) { return cpu->pc; }

/* pc = pc + 4 */
inline void increase_pc(cpu_t *cpu) { cpu->pc += 4; }

void set_pc_value(cpu_t *cpu, u32 address) {
    if (address % 4) {
        return;
    }

    cpu->pc = address;
}

pipeline_result_t get_IF_ID_pregister(cpu_t *cpu) {
    return get_pipeline_result(&cpu->pipeline_register, IF_ID);
}

void set_IF_ID_pregister(cpu_t *cpu, pipeline_result_t pipeline_result) {
    set_pipeline_result(&cpu->pipeline_register, IF_ID, pipeline_result);
}

pipeline_result_t get_ID_EXE_pregister(cpu_t *cpu) {
    return get_pipeline_result(&cpu->pipeline_register, ID_EXE);
}

void set_ID_EXE_pregister(cpu_t *cpu, pipeline_result_t pipeline_result) {
    set_pipeline_result(&cpu->pipeline_register, ID_EXE, pipeline_result);
}

pipeline_result_t get_EXE_MEM_pregister(cpu_t *cpu) {
    return get_pipeline_result(&cpu->pipeline_register, EXE_MEM);
}

void set_EXE_MEM_pregister(cpu_t *cpu, pipeline_result_t pipeline_result) {
    set_pipeline_result(&cpu->pipeline_register, EXE_MEM, pipeline_result);
}

pipeline_result_t get_MEM_WB_register(cpu_t *cpu) {
    return get_pipeline_result(&cpu->pipeline_register, MEM_WB);
}

void set_MEM_WB_pregister(cpu_t *cpu, pipeline_result_t pipeline_result) {
    set_pipeline_result(&cpu->pipeline_register, MEM_WB, pipeline_result);
}
