#ifndef MEMORY_H
#define MEMORY_H

#include <array>

#include "common.hpp"

/* 1 MiB */
#define MEMORY_SIZE 1024 * 1024

enum class MemStatus { Ok, Error };
struct MemResult {
    MemStatus status;
    u8        data;

    MemResult() : status(MemStatus::Error), data(0) {};
    MemResult(u8 data) : status(MemStatus::Ok), data(data) {};
};

struct Memory {
    std::array<u8, MEMORY_SIZE> data;

    Memory() : data{0} {};

    MemResult read_byte(u32 addr);
    MemResult write_byte(u32 addr, u8 data);
};

#endif /* MEMORY_H */
