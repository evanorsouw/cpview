
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_jmp_ind(uint8_t opcode)
{
	return instruction(opcode, "JMP", operand::Indirect, operand::None)
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "t2h")
		.nextStep()
		.addr("pc").addroff(0).busrd().clock("t2l")
		.nextStep()
		.addr("t2").addroff(0).busrd().addrinc(1).clock("t1", "t2h")
		.nextStep()
		.addr("t1").addroff(0).busrd().clock("t2l")
		.nextStep()
		.addr("t2").busrd().addrinc(1).clock("pc", "load");
}
