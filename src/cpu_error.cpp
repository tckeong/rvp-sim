#include "cpu_error.hpp"

std::string CpuError::to_string() const {
    switch (value) {
        case NoError:
            return "No error occurs.";
        case InvalidMemoryAccess:
            return "Invalid memory access.";
        case InvalidInstruction:
            return "Invalid instruction.";
        case InvalidRegister:
            return "Invalid register.";
        case InvalidPipelineRegister:
            return "Invalid pipeline register.";
        case MisalignedAddress:
            return "Misaligned address.";
        default:
            return "UNKNOWN";
    }
}
