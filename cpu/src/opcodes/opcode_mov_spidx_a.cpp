
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_mov_spidx_a(uint8_t opcode)
{
	return instruction(opcode, "MOV", operand::SPIndexedX, operand::A)
		.func("a").alua("a").aluoe()
		.addr("sp").addroff("x").buswr()
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");

}
