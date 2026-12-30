#ifndef COMMON_H
#define COMMON_H

#include <cstdint>
#include <print>
#include <vector>
#include <string>

/* little endian to value */
#define le2v(b1, b2, b3, b4) (((u32)b1 | ((u32)b2) << 8 | ((u32)b3) << 16 | ((u32)b4) << 24))

using u8  = uint8_t;
using u16 = uint16_t;
using u32 = uint32_t;
using u64 = uint64_t;

using i8  = int8_t;
using i16 = int16_t;
using i32 = int32_t;
using i64 = int64_t;


#endif /* COMMON_H */
