#ifndef COMMON_H
#define COMMON_H

#include <stdint.h>
#include <string.h>

#define mem_init(ptr, n) memset(ptr, 0, n)

/* little endian to value */
#define le2v(b1, b2, b3, b4) (u32) b1 | ((u32)b2) << 8 | ((u32)b3) << 16 | ((u32)b4) << 24

typedef uint8_t  u8;
typedef int8_t   i8;
typedef uint32_t u32;
typedef int32_t  i32;

#endif /* COMMON_H */
