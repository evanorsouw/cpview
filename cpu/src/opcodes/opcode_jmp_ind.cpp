
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_jmp_ind(uint8_t opcode)
{
	return instruction(opcode, "JMP", operand::Indirect, operand::None)
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2h")
		.nextStep()
		.addr("pc").addroff(0).busrd().clock("tmp2l")
		.nextStep()
		.addr("tmp2").addroff(0).busrd().addrinc(1).clock("tmp1", "tmp2h")
		.nextStep()
		.addr("tmp1").addroff(0).busrd().clock("tmp2l")
		.nextStep()
		.addr("tmp2").busrd().addrinc(1).clock("pc", "load");
}
