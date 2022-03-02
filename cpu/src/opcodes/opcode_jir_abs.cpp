
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_jir_abs(uint8_t opcode)
{
	return instruction(opcode, "JSR", operand::Absolute, operand::None)
	;
}
