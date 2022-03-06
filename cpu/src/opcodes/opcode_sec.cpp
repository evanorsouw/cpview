
#include "instruction.h"
#include "operand.h"

using namespace cpview;

/**
 * \brief Set the carry flag.
 */
instruction opcode_sec(uint8_t opcode)
{
	return instruction(opcode, "SEC", operand::None, operand::None)
		.func("a").alua("a").flags("calc").carry(1).clock("c")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
