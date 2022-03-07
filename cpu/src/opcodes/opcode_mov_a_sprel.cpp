
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_mov_a_sprel(uint8_t opcode)
{
	return instruction(opcode, "MOV", operand::A, operand::SPRelative)
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2l")
		.nextStep()
		.addr("sp").addroff("tmp2l").busrd().func("b").alub("bus").clock("a", "nz")//.flags("calc")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");

}
