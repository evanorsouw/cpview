
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_ret(uint8_t opcode)
{
	return instruction(opcode, "RET", operand::None, operand::None)
		.addr("sp").addroff(1).addrinc(1).busrd().clock("tmp2h","sp")
		.nextStep()
		.addr("sp").addroff(1).addrinc(1).busrd().clock("tmp2l","sp")
		.nextStep()
		.addr("tmp2").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
