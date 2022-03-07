
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_mov_abs_a(uint8_t opcode)
{
    return instruction(opcode, "MOV", operand::Absolute, operand::A)
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2h")
        .nextStep()
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2l")
	    .nextStep()
        .func("a").alua("a").aluoe().addr("tmp2").addroff(0).buswr()
		.nextStep()
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
