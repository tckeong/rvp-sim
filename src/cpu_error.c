#include "cpu_error.h"

char *get_cpu_error_message(cpu_error_t cpu_error) {
    switch (cpu_error) {
        case INVALID_MEM_ACCESS:
            return "Invalid memory access.";
        default:
            return "No error occurs.";
    }
}
