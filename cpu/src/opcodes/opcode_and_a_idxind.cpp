
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_and_a_idxind(uint8_t opcode)
{
	return instruction(opcode, "AND", operand::A, operand::IndexedXIndirect)
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "t2h")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "t2l")
		.nextStep()
		.addr("t2").addroff("x").busrd().addrinc(1).clock("t1", "t2h")
		.nextStep()
		.addr("t1").addroff("x").busrd().clock("t2l")
		.nextStep()
		.addr("t2").addroff(0).busrd()
		.func("and").alua("a").alub("bus").regin("alu").clock("a", "nz")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
