#include "memory.hpp"

MemResult Memory::read_byte(u32 addr) {
    if (addr >= MEMORY_SIZE) {
        return MemResult();
    }

    return MemResult(data[addr]);
}

MemResult Memory::write_byte(u32 addr, u8 data) {
    if (addr >= MEMORY_SIZE) {
        return MemResult();
    }

    this->data[addr] = data;
    return MemResult(data);
}