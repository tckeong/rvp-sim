#ifndef HAZARD_H
#define HAZARD_H

#include "common.hpp"
#include "instruction.hpp"
#include "types.hpp"

/* ID: register file read, with write-before-read bypass from the WB stage */
u32 read_register(Machine *machine, u32 reg);

/* EX: forward rs from the instruction in MEM (1 older), then WB (2 older) */
u32 forward_operand(Machine *machine, const RegisterStatus &rs);

/* ID and IF: the instruction in ID reads the rd of a LW currently in EX */
bool load_stall(Machine *machine);

#endif /* HAZARD_H */
