
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_mov_y_abs(uint8_t opcode)
{
    return instruction(opcode, "MOV", operand::Y, operand::Absolute)
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2h")
        .nextStep()
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2l")
	    .nextStep()
        .addr("tmp2").addroff(0).busrd().func("b").alub("bus").regin("alu").clock("y", "nz")
		.nextStep()
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}

