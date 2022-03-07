
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_mov_a_idxind(uint8_t opcode)
{
	return instruction(opcode, "MOV", operand::A, operand::IndexedXIndirect)
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2h")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2l")
		.nextStep()
		.addr("tmp2").busrd().addrinc(1).addroff("x").clock("tmp1", "tmp2h")
		.nextStep()
		.addr("tmp1").busrd().addroff("x").clock("tmp2l")
		.nextStep()
		.addr("tmp2").addroff(0).func("b").alub("bus").busrd().clock("a", "nz")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
