#ifndef MEMORY_H
#define MEMORY_H

#include <array>
#include <optional>

#include "common.hpp"

/* 1 MiB */
#define MEMORY_SIZE 1024 * 1024

enum class MemStatus { Ok, Error };
struct MemResult {
    MemStatus status;
    u8        data;

    MemResult()
        : status(MemStatus::Error),
          data(0) {};
    MemResult(u8 data)
        : status(MemStatus::Ok),
          data(data) {};
};

struct Memory {
    std::array<u8, MEMORY_SIZE> data;

    Memory()
        : data{0} {};

    MemResult read_byte(u32 addr);
    MemResult write_byte(u32 addr, u8 data);

    /* little-endian word access; fails without side effects if any byte is out of range */
    /* alignment is not checked here */
    std::optional<u32> read_word(u32 addr) const;
    bool               write_word(u32 addr, u32 value);

    void reset() { data.fill(0); }
};

#endif /* MEMORY_H */
