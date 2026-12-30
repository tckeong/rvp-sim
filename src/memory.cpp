#include "memory.hpp"

MemResult Memory::read_byte(u32 addr)
{
    if (addr >= MEMORY_SIZE) {
        return MemResult();
    }

    return MemResult(data[addr]);
}

MemResult Memory::write_byte(u32 addr, u8 data)
{
    if (addr >= MEMORY_SIZE) {
        return MemResult();
    }

    this->data[addr] = data;
    return MemResult(data);
}

/* u64 so that addr + 4 cannot wrap around */
static bool word_in_range(u32 addr) { return static_cast<u64>(addr) + 4 <= MEMORY_SIZE; }

std::optional<u32> Memory::read_word(u32 addr) const
{
    if (!word_in_range(addr)) {
        return std::nullopt;
    }

    return le2v(data[addr], data[addr + 1], data[addr + 2], data[addr + 3]);
}

bool Memory::write_word(u32 addr, u32 value)
{
    if (!word_in_range(addr)) {
        return false;
    }

    for (u32 i = 0; i < 4; i++) {
        data[addr + i] = (value >> (8 * i)) & 0xFF;
    }

    return true;
}
