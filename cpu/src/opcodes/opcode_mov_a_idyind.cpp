
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_mov_a_idyind(uint8_t opcode)
{
	return instruction(opcode, "MOV", operand::A, operand::IndexedYIndirect)
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "t2h")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "t2l")
		.nextStep()
		.addr("t2").busrd().addrinc(1).addroff("y").clock("t1", "t2h")
		.nextStep()
		.addr("t1").busrd().addroff("y").clock("t2l")
		.nextStep()
		.addr("t2").addroff(0).busrd().func("b").alub("bus").clock("a", "nz")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
