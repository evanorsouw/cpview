
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_mov_a_sprel(uint8_t opcode)
{
	return instruction(opcode, "MOV", operand::A, operand::SPRelative)
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "t2l")
		.nextStep()
		.addr("sp").addroff("t2l").busrd().func("b").alub("bus").clock("a", "nz")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");

}
