
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_jz(uint8_t opcode)
{
	return instruction(opcode, "JZ", operand::PCRelative, operand::None)
		.addr("pc").addroff(0).busrd().addrinc("bus").clock("pc")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load")
		.branch("Z")
		.addrinc(1).clock("pc")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
