#ifndef RISCV_REGISTER_H
#define RISCV_REGISTER_H

#include "common.hpp"

#include <queue>
#include <optional>

/* all callee saved pointer must be restored when return from function */
enum class RiscvRegisterName {
    /* zero: always 0, writes are discarded */
    X0 = 0,

    /* ra: return address after function call */
    X1,

    /* sp: stack pointer */
    X2,

    /* gp: global base pointer */
    X3,

    /* tp: thread pointer */
    X4,

    /* t0: temporary */
    X5,

    /* t1: temporary */
    X6,

    /* t2: temporary */
    X7,

    /* s0/fp: callee saved pointer; frame pointer */
    X8,

    /* s1: callee saved pointer */
    X9,

    /* a0: argument 1 / return value 1 */
    X10,

    /* a1: argument 2 / return value 2 */
    X11,

    /* a2: argument 3 */
    X12,

    /* a3: argument 4 */
    X13,

    /* a4: argument 5 */
    X14,

    /* a5: argument 6 */
    X15,

    /* a6: argument 7 */
    X16,

    /* a7: argument 8 */
    X17,

    /* s2: callee saved pointer */
    X18,

    /* s3: callee saved pointer */
    X19,

    /* s4: callee saved pointer */
    X20,

    /* s5: callee saved pointer */
    X21,

    /* s6: callee saved pointer */
    X22,

    /* s7: callee saved pointer */
    X23,

    /* s8: callee saved pointer */
    X24,

    /* s9: callee saved pointer */
    X25,

    /* s10: callee saved pointer */
    X26,

    /* s11: callee saved pointer */
    X27,

    /* t3: temporary */
    X28,

    /* t4: temporary */
    X29,

    /* t5: temporary */
    X30,

    /* t6: temporary */
    X31
};

class RiscvRegister
{
public:
    RiscvRegister()
        : value(0) {};

    u32  get_value() const { return value; }
    void set_value(u32 value) { this->value = value; }

private:
    u32 value;
};

#endif /* RISCV_REGISTER_H */