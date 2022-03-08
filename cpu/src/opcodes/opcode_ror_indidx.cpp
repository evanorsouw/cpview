
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_ror_indidx(uint8_t opcode)
{
	return instruction(opcode, "ROR", operand::IndirectIndexedX, operand::None)
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2h")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2l")
		.nextStep()
		.addr("tmp2").addroff(0).busrd().addrinc(1).clock("tmp1", "tmp2h")
		.nextStep()
		.addr("tmp1").addroff(0).busrd().clock("tmp2l")
		.nextStep()
		.addr("tmp2").addroff("x").busrd().clock("tmp1", "tmp2l")
		.nextStep()
		.func("shr").alua("tmp2l").carry("flags").regin("alu").aluoe().clock("nz", "c")
		.addr("tmp1").addroff("x").buswr()
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
