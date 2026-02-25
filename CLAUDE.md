# project

This project contains a core library with digital simulation elements, an d8bit cpu library build with it all with the intent of creating a large physical PCB that visualizes the inner operations of a CPU.

# my rules
- read ai_rules/cpp.md
- read ai_rules/rust.md
- read ai_rules/testcases.md
- read ai_rules/personality.md
- read ai_rules/documentation.md
- use LF for all text based documents

# project structure

- 'core' is a library that contains the digital elements from which digital circuits can be build.
- 'cpu' is library that contains the circuit for an 8bit CPU.
- 'assembler' is a library that can assemble/disassemble assembly to and from machinecode.
- 'asm' is the commandline wrapper arround 'assembler'
- the cpu is micro-code based
- the microcode is in cpu/ucode.json, used by 'cpu' as well as 'assembler'

# project specific

- everything CPP related that is created during a build goes into directory build

IMPORTANT: 
The focus is now on the porting all C++ code to rust. 
This porting is an activcity i use to improve my rust skills.
The toplevel 'rust' directory is where all ported rustcode will reside.

