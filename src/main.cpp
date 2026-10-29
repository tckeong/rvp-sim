#include <print>

#include "machine.hpp"

int main()
{
    Machine       machine;
    MachineStatus status = machine.run();

    std::print("{}\n", status.message);

    return 0;
}
