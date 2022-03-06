
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_jmp_idyind(uint8_t opcode)
{
	return instruction(opcode, "JMP", operand::IndexedYIndirect, operand::None)
		.addr("pc").busrd().addrinc(1).clock("pc", "tmp2h")
		.nextStep()
		.addr("pc").busrd().clock("tmp2l")
		.nextStep()
		.addr("tmp2").busrd().addrinc(1).addroff("y").clock("tmp1", "tmp2h")
		.nextStep()
		.addr("tmp1").busrd().addroff("y").clock("tmp2l")
		.nextStep()
		.addr("tmp2").busrd().addrinc(1).clock("pc", "load");
}
