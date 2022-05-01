
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_mov_a_idxind(uint8_t opcode)
{
	return instruction(opcode, "MOV", operand::A, operand::IndexedXIndirect)
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "t2h")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "t2l")
		.nextStep()
		.addr("t2").busrd().addrinc(1).addroff("x").clock("t1", "t2h")
		.nextStep()
		.addr("t1").busrd().addroff("x").clock("t2l")
		.nextStep()
		.addr("t2").addroff(0).func("b").alub("bus").busrd().clock("a", "nz")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
