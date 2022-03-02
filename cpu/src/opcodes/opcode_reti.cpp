
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_reti(uint8_t opcode)
{
	return instruction(opcode, "RETI", operand::None, operand::None)
	;
}
