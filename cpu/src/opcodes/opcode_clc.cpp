
#include "instruction.h"
#include "operand.h"

using namespace cpview;

/**
 * \brief Clear the carry flag.
 */
instruction opcode_clc(uint8_t opcode)
{
	return instruction(opcode, "CLC", operand::None, operand::None)
		.func("a").alua("a").flags("calc").carry(0).clock("c")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
