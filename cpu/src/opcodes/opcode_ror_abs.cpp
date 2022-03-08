
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_ror_abs(uint8_t opcode)
{
	return instruction(opcode, "ROR", operand::Absolute, operand::None)
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2h")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2l")
		.nextStep()
		.addr("tmp2").addroff(0).busrd().clock("tmp1", "tmp2l")
		.nextStep()
		.addr("tmp1").addroff(0).buswr()
		.alua("tmp2l").func("shr").carry("flags").regin("alu").aluoe().clock("nz", "c")
		.nextStep()
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
