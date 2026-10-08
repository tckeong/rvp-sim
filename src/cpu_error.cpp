#include "cpu_error.hpp"

std::string CpuError::to_string() const {
    switch (value) {
        case InvalidMemoryAccess:
            return "Invalid memory access.";
        default:
            return "No error occurs.";
    }
}
