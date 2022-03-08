
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_not_idy(uint8_t opcode)
{
	return instruction(opcode, "NOT", operand::IndexedY, operand::None)
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2h")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2l")
		.nextStep()
		.addr("tmp2").addroff("y").busrd().clock("tmp1", "tmp2l")
		.nextStep()
		.addr("tmp1").addroff("y").func("not").alua("tmp2l").regin("alu").buswr().aluoe().clock("nz")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
