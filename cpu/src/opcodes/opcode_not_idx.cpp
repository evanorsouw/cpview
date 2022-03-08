
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_not_idx(uint8_t opcode)
{
	return instruction(opcode, "NOT", operand::IndexedX, operand::None)
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2h")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2l")
		.nextStep()
		.addr("tmp2").addroff("x").busrd().clock("tmp1", "tmp2l")
		.nextStep()
		.addr("tmp1").addroff("x").func("not").alua("tmp2l").regin("alu").buswr().aluoe().clock("nz")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
