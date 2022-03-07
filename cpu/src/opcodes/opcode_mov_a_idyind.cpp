
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_mov_a_idyind(uint8_t opcode)
{
	return instruction(opcode, "MOV", operand::A, operand::IndexedYIndirect)
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2h")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2l")
		.nextStep()
		.addr("tmp2").busrd().addrinc(1).addroff("y").clock("tmp1", "tmp2h")
		.nextStep()
		.addr("tmp1").busrd().addroff("y").clock("tmp2l")
		.nextStep()
		.addr("tmp2").addroff(0).busrd().func("b").alub("bus").clock("a", "nz")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
