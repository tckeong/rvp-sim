#include "pipeline.h"

#include "pipeline_types.h"
#include "types.h"
#include "fetch.h"
#include "decode.h"
#include "execute.h"
#include "mem_access.h"
#include "writeback.h"

static pipeline_result_t pipeline_rising_edge(machine_t *machine) {
    pipeline_result_t presult;

    presult = fetch(machine, CLOCK_RISING_EDGE);
    if (presult.state == PSTATE_FAULT) {
        return presult;
    }

    presult = decode(machine, CLOCK_RISING_EDGE);
    if (presult.state == PSTATE_FAULT) {
        return presult;
    }

    presult = execute(machine, CLOCK_RISING_EDGE);
    if (presult.state == PSTATE_FAULT) {
        return presult;
    }

    presult = mem_access(machine, CLOCK_RISING_EDGE);
    if (presult.state == PSTATE_FAULT) {
        return presult;
    }

    presult = writeback(machine, CLOCK_RISING_EDGE);
    if (presult.state == PSTATE_FAULT) {
        return presult;
    }

    return presult;
}

static pipeline_result_t pipeline_falling_edge(machine_t *machine) {
    pipeline_result_t presult;

    presult = fetch(machine, CLOCK_FALLING_EDGE);
    if (presult.state == PSTATE_FAULT) {
        return presult;
    }

    presult = decode(machine, CLOCK_FALLING_EDGE);
    if (presult.state == PSTATE_FAULT) {
        return presult;
    }

    presult = execute(machine, CLOCK_FALLING_EDGE);
    if (presult.state == PSTATE_FAULT) {
        return presult;
    }

    presult = mem_access(machine, CLOCK_FALLING_EDGE);
    if (presult.state == PSTATE_FAULT) {
        return presult;
    }

    presult = writeback(machine, CLOCK_FALLING_EDGE);
    if (presult.state == PSTATE_FAULT) {
        return presult;
    }

    return presult;
}

pipeline_result_t pipeline_tick(machine_t *machine) {
    pipeline_result_t presult;

    presult = pipeline_rising_edge(machine);
    if (presult.state == PSTATE_FAULT) {
        return presult;
    }

    presult = pipeline_falling_edge(machine);

    return presult;
}
