#include <stdio.h>

#include "machine.h"

int main() {
    machine_t        machine = machine_init();
    machine_result_t result  = machine_run(&machine);

    printf("%s\n", result.state_message);

    return 0;
}
