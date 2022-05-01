
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_jmp_idyind(uint8_t opcode)
{
	return instruction(opcode, "JMP", operand::IndexedYIndirect, operand::None)
		.addr("pc").busrd().addrinc(1).clock("pc", "t2h")
		.nextStep()
		.addr("pc").busrd().clock("t2l")
		.nextStep()
		.addr("t2").busrd().addrinc(1).addroff("y").clock("t1", "t2h")
		.nextStep()
		.addr("t1").busrd().addroff("y").clock("t2l")
		.nextStep()
		.addr("t2").busrd().addrinc(1).clock("pc", "load");
}
