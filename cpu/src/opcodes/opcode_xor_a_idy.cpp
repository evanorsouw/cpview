
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_xor_a_idy(uint8_t opcode)
{
    return instruction(opcode, "XOR", operand::A, operand::IndexedY)
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "t2h")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "t2l")
		.nextStep()
		.addr("t2").addroff("y").busrd()
		.func("xor").alua("a").alub("bus").regin("alu").clock("a", "nz")
        .nextStep()
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
