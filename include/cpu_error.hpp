#ifndef CPU_ERROR_H
#define CPU_ERROR_H

#include <string>

class CpuError
{
public:
    enum Kind {
        NoError = 0,
        InvalidMemoryAccess,
        InvalidInstruction,
        InvalidRegister,
        InvalidPipelineRegister
    };

    CpuError(Kind value)
        : value(value) {};

    std::string to_string() const;

private:
    Kind value;
};

#endif /* CPU_ERROR_H */
