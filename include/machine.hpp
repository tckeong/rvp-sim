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
          message{0} {};
    MachineStatus(MachineState::Kind state, const std::string message)
        : state(state),
          message(message) {};

    std::string error_message() const { return message; }
};

struct Machine {
    Cpu    cpu;
    Memory memory;

    Machine()
        : cpu(),
          memory() {};

    MachineStatus set_memory(const std::vector<u8> &data, u32 start_addr);
    MachineStatus set_eop_instruction(i32 addr = -1);
    MachineStatus run();
};

#endif /* MACHINE_H */
