#ifndef CPU_ERROR_H
#define CPU_ERROR_H

typedef enum { NO_ERROR = 0, INVALID_MEM_ACCESS } cpu_error_t;

char *get_cpu_error_message(cpu_error_t cpu_error);

#endif /* CPU_ERROR_H */
