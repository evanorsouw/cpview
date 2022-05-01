
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_not_idxind(uint8_t opcode)
{
	return instruction(opcode, "NOT", operand::IndexedXIndirect, operand::None)
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "t2h")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "t2l")
		.nextStep()
		.addr("t2").addroff("x").busrd().addrinc(1).clock("t1", "t2h")
		.nextStep()
		.addr("t1").addroff("x").busrd().clock("t2l")
		.nextStep()
		.addr("t2").addroff(0).busrd().clock("t1", "t2l")
		.nextStep()
		.func("not").alua("t2l").regin("alu").aluoe().clock("nz")
		.addr("t1").addroff(0).buswr()
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
