# CPView - CPU Visualization Project


> **THIS PROJECT IS FAR FROM COMPLETE AND HEAVILY UNDER CONSTRUCTION**

CPView is a digital circuit simulation project with the goal of creating a large PCB that visualizes the internals of a custom [CPU](cpu/doc/readme.md). Using LEDs, signal pathways illuminate as instructions are decoded and executed, allowing viewers to observe the inner workings of a processor in real-time. The clock can be controlled and stopped to step through execution manually.

Here is a first rough idea how the CPU is to be visualized on a PCB. The lines you see would become trails of tiny LEDs and each register, mux and latch would show their value using 7 segment displays. The section of the left is a knob to control the clock speed (even go back in time) and the display would show memory content, assembly and other textual/graphical information to explain what is going on.

![PCB](doc/images/visual.drawio.png)

The project consists of a simulation library for digital circuits, a custom CPU implementation, and an assembler for writing programs.

## 1. Building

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

### 1.1 Linux Setup (Ubuntu/Debian)

Install the required build tools:

```bash
sudo apt update
sudo apt install build-essential cmake ninja-build
```

Then build:
```bash
cmake -B build -G Ninja
cmake --build build
ctest --test-dir build
```

### 1.2 Windows from WSL to integrate Claude

To use claude on Windows is a challenge since Claude needs a bash environment. The suggested solution from Claude is to install Git-for-Windows but which has its own MSYS2 environment. Then addition the build-toolchain to this git-msys2 installation is tricky to maintain hence undesirable. A more convenient solution is to use WSL2 for this.

* Start a WSL2 shell on Windows and complete the Claude installation as described here; https://code.claude.com/docs/en/setup#installation
* Install the required toolchain;
    ```
   sudo apt update
   sudo apt install build-essential cmake git
   ```
* Now respectively configure, build and test everything;
  ```
  cd <project-root>
  cmake -B build
  cmake --build build
  ctest --test-dir build
  ```
* When needed, Claude will also be able to compile and check output if needed.

### 1.3 Windows Command-Line Setup (without Visual Studio)

To build from the Windows command line without Visual Studio, install MSYS2 with MinGW-w64. Note that using Claude in this scenario is possible, you have to install Git-for-Windows but in that context Claude will not be able to compile or run your code (see also previous section). 

* Download and install [MSYS2](https://www.msys2.org/) from https://github.com/msys2/msys2-installer/releases. There are 2 options here;
    1. **Download the automatic installer.**  
    Run the installer and afterwards everything is readily available. Files and settings may be stored in registry and other locations outside the installation.
    1. **Download the portable installer.**  
    I prefer the portable one since it gives more control on what is installed on the system. In case of a portable installation run the self-extracting executable (`*sfx*`), to in the directory of choice (e.g. `c:\portable\msys64`) and extend the `PATH` variable to include `c:\portable\msys64\ucrt64\bin`. No registry settings, user or other system files. Everything is on `c:\portable\msys64`.

**MSYS2 note:** The MSYS2 installation has a `./usr/bin` directgory which contains primarily MSYS2 environment tools. They are used when starting the `./ucrt64.exe` shell. They are build using the POSIX simulation layer. Their intended use is for managing the packages that are actually installed for use under native windows. The `./ucrt64/bin` directory is what is used on native windows. It is initially empty and populated by installing packages via the `ucrt64.exe` shell.

Now install the required tools for this project;

1. Open the MSYS2 UCRT64 terminal:
   ```bash
   c:\portable\msys64\ucrt64.exe
   ```
   Then install the required tools;
   ```bash
   pacman -Syu
   pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja
   ```

1. Build from a new Windows command prompt:
   ```cmd
   cmake -B build -G Ninja
   cmake --build build
   ctest --test-dir build
   ```

**Portability note:** The MSYS2 installation is portable if you keep the same install path (e.g., `C:\msys64`) on all systems. To copy to another machine, copy the entire `C:\msys64` folder and add `C:\msys64\ucrt64\bin` to the PATH. Some config files contain hardcoded paths, so changing the install location may cause issues.

## 2. Project Structure

### 2.1 `core/` - Digital Simulation Library (Header-only)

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

### 2.2 `cpu/` - Custom CPU Implementation

A microcode-driven CPU built using the core simulation library. Located in the `cpview` namespace.

- **`cpu`** - Main CPU class with data bus, address bus, and registers (PC, SP, A, X, Y, T, FLAGS)
- **`udecoder`** - Microcode decoder that reads JSON microcode definitions from `ucode.json`
- **`alu`** - Arithmetic Logic Unit

The CPU supports a rich set of addressing modes including immediate, register, direct, indirect, indexed, stack-relative, and PC-relative addressing with pre-decrement and post-increment variants.

### 2.3 `assembler/` - Assembler Library

Assembler and disassembler for the CPU. Reads instruction definitions from `cpu/ucode.json`.

**Supported features:**
- Addressing modes: immediate, register, direct, indirect, indexed, stack-relative, pre/post increment
- Directives: `.org`, `.byte`, `.word`, `.dword`, `.string`
- Expressions with full operator precedence
- Labels and symbolic references

### 2.4 `asm/` - Assembler CLI

Command-line wrapper around the assembler library.

### 2.5 `shared/` - Common Utilities

Shared utilities used across modules (string tools, tokenizer).

### 2.6 `playground/` - Experimentation

Test area for experimenting with circuits and code generation. Contains examples of generated C code from the simulation.

### 2.7 `3rdparty/`

Third-party dependencies (GoogleTest, RapidJSON).

## 3. Running Tests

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

## 4. License

MIT License - see [LICENSE](LICENSE) for details.
