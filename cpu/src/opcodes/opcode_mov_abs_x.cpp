
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_mov_abs_x(uint8_t opcode)
{
    return instruction(opcode, "MOV", operand::Absolute, operand::X)
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2h")
        .nextStep()
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2l")
	    .nextStep()
        .func("a").alua("x").aluoe().addr("tmp2").addroff(0).buswr()
		.nextStep()
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
