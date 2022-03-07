
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_mov_spidy_a(uint8_t opcode)
{
	return instruction(opcode, "MOV", operand::SPIndexedY, operand::A)
		.func("a").alua("a").aluoe()
		.addr("sp").addroff("y").buswr()
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");

}
