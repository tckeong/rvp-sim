# rvp-sim

A cycle-level simulator of a classic five-stage RISC-V pipeline (IF → ID → EX → MEM → WB), written in C++23. It models pipeline registers, data forwarding, load-use stalls and branch flushes cycle by cycle, so you can watch exactly how each instruction moves through the pipeline.

> **Status:** early development. The pipeline core and hazard handling work and are tested. The simulator only supports a small subset of RV32I and cannot load program files yet; programs are given as byte arrays in C++ (see [Running a program](#running-a-program)).

## Features

- **Five-stage in-order pipeline** with explicit pipeline registers between stages.
- **Data hazard handling:**
  - forwarding into EX from the MEM and WB stages,
  - a register-file bypass in ID (write-before-read),
  - a one-cycle stall for load-use dependencies.
- **Control hazard handling:** branches and jumps are resolved at the start of MEM. A taken branch flushes the two younger instructions (2-cycle penalty). There is no branch prediction; fetch always continues at `pc + 4`.
- **1 MiB byte-addressed, little-endian memory.**
- **Per-cycle trace** of the instruction leaving WB.

### Supported instructions

| Instruction | Format | Semantics |
| --- | --- | --- |
| `add rd, rs1, rs2` | R | `rd = rs1 + rs2` |
| `addi rd, rs1, imm` | I | `rd = rs1 + sext(imm)` |
| `lw rd, imm(rs1)` | I | `rd = mem32[rs1 + sext(imm)]` |
| `sw rs2, imm(rs1)` | S | `mem32[rs1 + sext(imm)] = rs2` |
| `beq rs1, rs2, imm` | B | `if (rs1 == rs2) pc = pc + sext(imm)` |
| `jal rd, imm` | J | `rd = pc + 4; pc = pc + sext(imm)` |
| `EOP` | custom | End of program, encoded as `0xFF000000` (bytes `00 00 00 FF`) |

Any other encoding currently decodes as a NOP **without raising an error**. See [Known limitations](#known-limitations).

## Requirements

- A C++23 compiler and standard library that provide `<print>` and `<format>`, such as GCC 14 or newer. Development uses GCC 15.2.
- CMake 3.20 or newer.
- GNU Make (optional), for the shortcuts below.

## Building and testing

The build is defined in `CMakeLists.txt`:

```sh
cmake -S . -B build                          # configure
cmake --build build -j4                      # build build/rvp-sim and the tests
ctest --test-dir build --output-on-failure   # run every test
```

`ctest` does not rebuild anything, so build first after changing code. Add `-R test_timing` to run a single test.

To run the tests with AddressSanitizer and UndefinedBehaviorSanitizer, use a separate build directory:

```sh
cmake -S . -B build/sanitize -DRVP_SANITIZE=ON
cmake --build build/sanitize -j4
ctest --test-dir build/sanitize --output-on-failure
```

The `Makefile` wraps these commands:

```sh
make            # configure and build
make test       # build, then run every test
make sanitize   # build and run the tests with the sanitizers
make clean      # remove build/
make help       # list targets
```

Each `test_*.cpp` file in `tests/` or a subfolder is a standalone program with its own `main()`, linked against the simulator sources. New files are picked up automatically. CTest runs all of them, even if one fails, and prints a summary.

## Running a program

There is no program loader yet, and `build/rvp-sim` only runs an empty program. To run your own code, write the machine code bytes into memory and step the pipeline:

```cpp
#include "machine.hpp"
#include "pipeline.hpp"

int main()
{
    /* little-endian machine code */
    std::vector<u8> program = {
        0x93, 0x00, 0x20, 0x00, // addi x1, x0, 2
        0x13, 0x01, 0x00, 0x00, // addi x2, x0, 0
        0x13, 0x01, 0x11, 0x00, // loop: addi x2, x2, 1
        0x93, 0x80, 0xF0, 0xFF, //       addi x1, x1, -1
        0x63, 0x86, 0x00, 0x00, //       beq  x1, x0, +12  (to eop)
        0x6F, 0xF0, 0x5F, 0xFF, //       jal  x0, -12      (to loop)
        0x13, 0x01, 0xF0, 0xFF, //       addi x2, x0, -1   (skipped)
        0x00, 0x00, 0x00, 0xFF  // eop
    };

    Machine machine;
    machine.set_memory(program, 0);
    machine.cpu.set_pc(0);

    PipelinePayload payload;
    do {
        payload = pipeline_tick(&machine); /* one clock cycle */
    } while (!payload.is_end());

    if (payload.state == PipelineState::Fault) {
        std::print("fault: {}\n", machine.cpu.error_message());
        return 1;
    }

    std::print("x1 = {}, x2 = {}\n", *machine.cpu.get_register(RiscvRegisterName::X1),
               *machine.cpu.get_register(RiscvRegisterName::X2));
    return 0;
}
```

Expected output: `x1 = 0, x2 = 2`.

The easiest way to build this is to save it as `tests/test_<name>.cpp` and run `make test`. Some things to know:

- **Always end the program with `EOP`.** The loop stops when `EOP` reaches WB. Without it, the loop runs until a fault, or forever if the program loops.
- **`pipeline_tick` returns the payload of the instruction leaving WB** in that cycle. Print `payload.to_string()` inside the loop to get a per-cycle trace.
- **Avoid `Machine::run()` for loaded programs.** It writes an `EOP` over the word at the current PC, which overwrites the first instruction of a program loaded there.

## How the pipeline works

Each call to `pipeline_tick` simulates one cycle in two phases:

1. **Rising edge:** each stage copies the previous stage's `Next` register into its own `Current` register. MEM also resolves branches here; a taken branch flushes IF, ID and EX and sets the PC.
2. **Falling edge:** each stage processes its `Current` register and writes the result to its `Next` register. WB writes the register file.

Hazards are detected by the hazard unit (`include/hazard.hpp`, `src/hazard.cpp`). It keeps no state; each check reads only the `Current` pipeline registers:

| Function | Used by | Purpose |
| --- | --- | --- |
| `read_register` | ID | Read a source register. If the instruction in WB is writing it this cycle, take the value from WB. |
| `forward_operand` | EX | Use the newest value of a source register: from MEM (one instruction older), else WB (two older), else the value read in ID. |
| `load_stall` | IF, ID | Detect a load-use hazard. ID then sends a bubble to EX, and IF holds the PC, so the stalled instruction is decoded again next cycle. |

Timing for common cases:

| Situation | Cost |
| --- | --- |
| ALU result used by the next instruction | 0 cycles (forwarded) |
| Load result used by the next instruction | 1 stall cycle |
| Taken branch or jump | 2 flushed instructions |
| Not-taken branch | 0 cycles |

## Project layout

```
include/             headers
  machine.hpp          Machine = Cpu + Memory; program setup and run loop
  cpu.hpp              register file, PC, pipeline register access, flush
  pipeline_types.hpp   PipelinePayload, PipelineRegisters, stage enums
  instruction.hpp      Operation, InstrFormat, Instruction, RegisterStatus
  hazard.hpp           forwarding, register bypass, load-use stall
  fetch.hpp ... writeback.hpp   one header per stage
src/                 implementations (one file per stage, plus cpu, memory, hazard, ...)
tests/
  test_common.hpp      TestCommon helper: load memory, run stages, run until EOP
  pipeline_tests/      stage-level tests, one file per stage
  test_dependency.cpp  whole-program run with a loop and dependent instructions
  test_functional.cpp  functional engine tests, and comparison with the pipeline
  test_hazard.cpp      forwarding, register bypass, load-use stalls and x0
  test_timing.cpp      cycle counts for forwarding, load-use stalls and branch penalties
CMakeLists.txt       build and test definitions
Makefile             shortcuts for the CMake commands
```

## Writing tests

`tests/test_common.hpp` provides `TestCommon`:

- `reset(bytes, start_addr, pc)` writes a program into memory and sets the PC.
- `set_test_functions({fetch, decode, ...})` + `run_single_instruction()` runs only the listed stages, which is useful for testing one stage.
- `run_until_eop()` runs the full pipeline until `EOP` reaches WB, printing each cycle.

Use `assert` for checks so a failing test exits non-zero and CTest reports it. `CMakeLists.txt` keeps `assert` enabled in the tests for every build type.

## Known limitations

- **Unknown or unsupported instructions run as NOPs** instead of raising an error.
- **A misaligned branch or jump target is silently ignored.** The pipeline is still flushed, so instructions are skipped.
- **Faults are not precise.** A fault stops the simulation immediately, even when it comes from a wrong-path fetch that a branch would have discarded, and before older instructions finish.
- **No program loader** (raw binary or ELF), and `EOP` is a custom instruction rather than `ecall` / `ebreak`.
- **No cycle limit**, so a program that never reaches `EOP` runs forever.
- **Only basic statistics:** `machine.stats` counts cycles and retired instructions, but not stalls, flushes or CPI.
- **`TestCommon::reset` does not clear** pipeline registers, the register file or the rest of memory between test cases.

## Roadmap

1. Raise errors for illegal instructions and misaligned targets, and add a maximum cycle count.
2. Fully reset the machine between tests, and add a hazard regression test.
3. Make faults precise: attach them to the instruction and raise them only when it reaches WB.
4. Collect statistics (cycles, retired instructions, stalls, flushes, CPI) and make tracing optional.
5. Load program files, replace `EOP` with `ecall` / `ebreak`, and add the rest of RV32I (`jalr`, the other branches, `lui`, `auipc`, the remaining ALU ops, byte and halfword loads and stores).
6. Restructure the pipeline: one control unit for stalls, flushes and redirects, a separate register type for each stage boundary, and a compute-then-commit clock tick.
