
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_mov_a_spidy(uint8_t opcode)
{
	return instruction(opcode, "MOV", operand::A, operand::SPIndexedY)
		.addr("sp").addroff("y").busrd().func("b").alub("bus").regin("alu").clock("a", "nz")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");

}
