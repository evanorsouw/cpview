
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_not_abs(uint8_t opcode)
{
	return instruction(opcode, "NOT", operand::Absolute, operand::None)
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2h")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2l")
		.nextStep()
		.addr("tmp2").addroff(0).busrd().clock("tmp1", "tmp2l")
		.nextStep()
		.addr("tmp1").addroff(0).buswr()
		.alua("tmp2l").func("not").regin("alu").aluoe().clock("nz")
		.nextStep()
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
