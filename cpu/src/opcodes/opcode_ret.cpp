
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_ret(uint8_t opcode)
{
	return instruction(opcode, "RET", operand::None, operand::None)
	;
}
