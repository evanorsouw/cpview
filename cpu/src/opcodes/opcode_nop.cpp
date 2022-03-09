
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_nop(uint8_t opcode)
{
	return instruction(opcode, "NOP", operand::None, operand::None)
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
