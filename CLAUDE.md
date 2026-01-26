# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Build Commands

This is a CMake project targeting C++20.

```bash
# Configure (from project root)
cmake -B build

# Build all
cmake --build build

# Run all tests
ctest --test-dir build

# Run specific test executable
./build/core/tst/core-test        # Core library tests
./build/cpu/tst/cpu-test          # CPU tests
./build/shared/tst/shared-test    # Shared library tests

# Run single test (using gtest filter)
./build/core/tst/core-test --gtest_filter=TestSuiteName.TestName
```

For Visual Studio 2019: Open folder as CMake project. Qt 6.2.3+ may be needed - set `CMAKE_PREFIX_PATH` in root CMakeLists.txt accordingly.

## Architecture Overview

This is a digital circuit simulation library that models circuits from basic gates to complete CPUs.

### Core Library (`core/`) - Header-only

The simulation foundation in the `sim` namespace:

- **`system`** - Central simulation controller. Manages all wires and elements, provides timing/stepping (`step()`, `stepTillStable()`, `stepRisingEdges()`), and can generate standalone C code from the circuit model.
- **`wire`** - Connections between elements. States: active low/high (AL/AH), passive low/high (PL/PH), open, undefined, short.
- **`element`** - Base class for all circuit components. Has inputs, outputs, latency, and a `process()` function.
- **`vector`** - Multi-bit wire bundle with arithmetic operations.

Key components derive from `element`:
- Gates: `land`, `lor`, `lnot`, `lnand`, `lnor`, `lxor`, `lxnor`
- Flip-flops: `dff`, `jkff`, `tff`
- Latches: `gatedlatch`, `clockedlatch`
- Multiplexing: `mux`, `demux`
- Bus support: `bus`, `driver` (for tri-state/open-collector outputs)
- Memory: `memory`, `adder`
- Utilities: `input`, `clock`, `reset`, `vectorconnector`, `wireconnector`

### CPU Library (`cpu/`)

The `cpview` namespace implements a microcode-driven CPU:

- **`cpu`** - Main CPU class with data bus, address bus, registers (PC, SP, A, X, Y, T, FLAGS)
- **`udecoder`** - Microcode decoder that reads JSON microcode definitions
- **`alu`** - Arithmetic Logic Unit

### Assembler (`assembler/`)

Assembler for the CPU with syntax documented in `assembler/doc/assembler-abnf.md`. Supports:
- Addressing modes: immediate, register, direct, indirect, indexed, stack-relative, pre/post increment
- Directives: `.org`, `.byte`, `.word`, `.string`
- Expressions with full operator precedence

### Shared (`shared/`)

Common utilities used across modules.

## Code Style Guidelines

- Prefer separate TEST cases per behavior instead of combining multiple behaviors in one test
- Prefer single-line inline method implementations inside the class declaration (not out-of-class)
