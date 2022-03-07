
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_mov_a_spidx(uint8_t opcode)
{
	return instruction(opcode, "MOV", operand::A, operand::SPIndexedX)
		.addr("sp").addroff("x").busrd().func("b").alub("bus").regin("alu").clock("a", "nz")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");

}
