
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_not_idx(uint8_t opcode)
{
	return instruction(opcode, "NOT", operand::IndexedX, operand::None)
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "t2h")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "t2l")
		.nextStep()
		.addr("t2").addroff("x").busrd().clock("t1", "t2l")
		.nextStep()
		.addr("t1").addroff("x").func("not").alua("t2l").regin("alu").buswr().aluoe().clock("nz")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
