# CPView - CPU Visualization Project

CPView is a digital circuit simulation project with the goal of creating a large PCB that visualizes the internals of a custom [CPU](cpu/doc/readme.md). Using LEDs, signal pathways illuminate as instructions are decoded and executed, allowing viewers to observe the inner workings of a processor in real-time. The clock can be controlled and stopped to step through execution manually.

Here is a first rough idea how the CPU is to be visualized on a PCB. The lines you see would become trails of tiny LEDs and each register, mux and latch would show their value using 7 segment displays. The section of the left is a knob to control the clock speed (even go back in time) and the display would show memory content, assembly and other textual/graphical information to explain what is going on.

![PCB](doc/images/visual.drawio.png)

The project consists of a simulation library for digital circuits, a custom CPU implementation, and an assembler for writing programs.

> **THIS PROJECT IS FAR FROM COMPLETE AND HEAVILY UNDER CONSTRUCTION**

## Building

This is a CMake project targeting C++20.

```bash
# Configure (from project root)
cmake -B build

# Build all
cmake --build build

# Run all tests
ctest --test-dir build
```

For Visual Studio: Open folder as CMake project. Qt 6.2.3+ may be needed - set `CMAKE_PREFIX_PATH` in root CMakeLists.txt accordingly.

## Project Structure

### `core/` - Digital Simulation Library (Header-only)

The foundation of the project. A standalone, header-only library for simulating digital circuits from basic gates to complex systems. Located in the `sim` namespace.

**Key components:**
- **`system`** - Central simulation controller. Manages wires and elements, provides timing/stepping (`step()`, `stepTillStable()`, `stepRisingEdges()`), and can generate standalone C code from the circuit model.
- **`wire`** - Connections between elements. States: active low/high (AL/AH), passive low/high (PL/PH), open, undefined, short.
- **`element`** - Base class for all circuit components with inputs, outputs, latency, and a `process()` function.
- **`vector`** - Multi-bit wire bundle with arithmetic operations.

**Available elements:**
- Logic gates: `land`, `lor`, `lnot`, `lnand`, `lnor`, `lxor`, `lxnor`
- Flip-flops: `dff`, `jkff`, `tff`
- Latches: `gatedlatch`, `clockedlatch`
- Multiplexing: `mux`, `demux`
- Bus support: `bus`, `driver` (tri-state/open-collector outputs)
- Memory: `memory`, `adder`
- Utilities: `input`, `clock`, `reset`, `vectorconnector`, `wireconnector`

The core library supports both combinatorial and clocked circuit simulation.

### `cpu/` - Custom CPU Implementation

A microcode-driven CPU built using the core simulation library. Located in the `cpview` namespace.

- **`cpu`** - Main CPU class with data bus, address bus, and registers (PC, SP, A, X, Y, T, FLAGS)
- **`udecoder`** - Microcode decoder that reads JSON microcode definitions from `ucode.json`
- **`alu`** - Arithmetic Logic Unit

The CPU supports a rich set of addressing modes including immediate, register, direct, indirect, indexed, stack-relative, and PC-relative addressing with pre-decrement and post-increment variants.

### `assembler/` - Assembler Library

Assembler and disassembler for the CPU. Reads instruction definitions from `cpu/ucode.json`.

**Supported features:**
- Addressing modes: immediate, register, direct, indirect, indexed, stack-relative, pre/post increment
- Directives: `.org`, `.byte`, `.word`, `.dword`, `.string`
- Expressions with full operator precedence
- Labels and symbolic references

### `asm/` - Assembler CLI

Command-line wrapper around the assembler library.

### `shared/` - Common Utilities

Shared utilities used across modules (string tools, tokenizer).

### `playground/` - Experimentation

Test area for experimenting with circuits and code generation. Contains examples of generated C code from the simulation.

### `3rdparty/`

Third-party dependencies (GoogleTest, RapidJSON).

## Running Tests

```bash
# Run all tests
ctest --test-dir build

# Run specific test executable
./build/core/tst/core-test        # Core library tests
./build/cpu/tst/cpu-test          # CPU tests
./build/shared/tst/shared-test    # Shared library tests

# Run single test (using gtest filter)
./build/core/tst/core-test --gtest_filter=TestSuiteName.TestName
```

## License

MIT License - see [LICENSE](LICENSE) for details.
