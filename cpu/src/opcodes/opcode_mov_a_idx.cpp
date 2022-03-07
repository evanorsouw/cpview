
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_mov_a_idx(uint8_t opcode)
{
    return instruction(opcode, "MOV", operand::A, operand::IndexedX)
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2h")
        .nextStep()
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2l")
	    .nextStep()
        .addr("tmp2").addroff("x").busrd().func("b").alub("bus").regin("alu").clock("a", "nz")
		.nextStep()
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
