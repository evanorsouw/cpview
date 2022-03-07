
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_mov_idx_a(uint8_t opcode)
{
    return instruction(opcode, "MOV", operand::IndexedX, operand::A)
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2h")
        .nextStep()
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2l")
	    .nextStep()
		.func("a").alua("a").aluoe().addr("tmp2").addroff("x").buswr()
		.nextStep()
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
