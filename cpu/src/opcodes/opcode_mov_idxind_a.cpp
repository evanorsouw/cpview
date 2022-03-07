
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_mov_idxind_a(uint8_t opcode)
{
	return instruction(opcode, "MOV", operand::IndexedXIndirect, operand::A)
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2h")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2l")
		.nextStep()
		.addr("tmp2").busrd().addrinc(1).addroff("x").clock("tmp1", "tmp2h")
		.nextStep()
		.addr("tmp1").busrd().addroff("x").clock("tmp2l")
		.nextStep()
		.func("a").alua("a").aluoe().addr("tmp2").addroff(0).buswr()
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
