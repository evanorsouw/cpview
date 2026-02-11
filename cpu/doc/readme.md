
# Introduction

This simple library contains the construction of a simple 8bit CPU.
The CPU was logically designed on 'paper' first.

![cpu](images/schematic2.drawio.png)

Next the using the elements from the [core](../../core/doc/readme.md) library were used to create a CPU implementation.
Most of the CPU code is in the [CPU class](src/cpu.cpp). The [ALU](src/alu.cpp) is created as a separate component as is the [microcode](../src/udecoder.cpp) section on the right side. The actual instruction provided by the CPU are encoded in [ucode.json](../ucode.json). This file is loaded by the CPU class to populate the `ucode-store`.

A few tests exist to check the interrupt and reset mechanisms of the CPU, but the bulk of the test cases are for testing the(side-)effects of the individual instructions.

The unittests in turn use the [assembler](../../assembler/doc/readme.md) library to assemble regular assembly into machinecode.