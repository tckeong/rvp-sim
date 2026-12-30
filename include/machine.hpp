#ifndef MACHINE_H
#define MACHINE_H

#include <string>
#include <vector>

#include "cpu.hpp"
#include "memory.hpp"

class MachineState
{
public:
    enum Kind { Running, Halted };

    MachineState(Kind value)
        : value(value) {};

    std::string to_string() const;

    bool operator==(const MachineState &other) const { return value == other.value; }
    bool operator!=(const MachineState &other) const { return value != other.value; }

private:
    Kind value;
};

struct MachineStatus {
    MachineState state;
    std::string  message;

    MachineStatus()
        : state(MachineState::Kind::Running),
          message{""} {};
    MachineStatus(MachineState::Kind state, const std::string message)
        : state(state),
          message(message) {};

    std::string error_message() const { return message; }
};

struct PipelineStats {
    /* clock cycles simulated by pipeline_tick */
    u64 cycles = 0;
    /* instructions that completed WB; bubbles and EOP are not counted */
    u64 retired = 0;
};

struct Machine {
    Cpu           cpu;
    Memory        memory;
    PipelineStats stats;

    Machine()
        : cpu(),
          memory(),
          stats() {};

    MachineStatus set_memory(const std::vector<u8> &data, u32 start_addr);
    MachineStatus set_eop_instruction(i32 addr = -1);
    MachineStatus run();
    void          reset();
};

#endif /* MACHINE_H */
