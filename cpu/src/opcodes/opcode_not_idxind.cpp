
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_not_idxind(uint8_t opcode)
{
	return instruction(opcode, "NOT", operand::IndexedXIndirect, operand::None)
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2h")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2l")
		.nextStep()
		.addr("tmp2").addroff("x").busrd().addrinc(1).clock("tmp1", "tmp2h")
		.nextStep()
		.addr("tmp1").addroff("x").busrd().clock("tmp2l")
		.nextStep()
		.addr("tmp2").addroff(0).busrd().clock("tmp1", "tmp2l")
		.nextStep()
		.func("not").alua("tmp2l").regin("alu").aluoe().clock("nz")
		.addr("tmp1").addroff(0).buswr()
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
