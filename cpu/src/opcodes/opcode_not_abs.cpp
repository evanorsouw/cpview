
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_not_abs(uint8_t opcode)
{
	return instruction(opcode, "NOT", operand::Absolute, operand::None)
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "t2h")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "t2l")
		.nextStep()
		.addr("t2").addroff(0).busrd().clock("t1", "t2l")
		.nextStep()
		.addr("t1").addroff(0).buswr()
		.alua("t2l").func("not").regin("alu").aluoe().clock("nz")
		.nextStep()
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
