
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_rti(uint8_t opcode)
{
	return instruction(opcode, "RTI", operand::None, operand::None)
		.addr("sp").addroff(1).addrinc(1).busrd().clrirq().clock("nz", "c", "sp")
		.nextStep()
		.addr("sp").addroff(1).addrinc(1).busrd().t2("data").regin("bus").clock("t2h", "sp", "i")
		.nextStep()
		.addr("sp").addroff(1).addrinc(1).busrd().clock("t2l", "sp")
		.nextStep()
		.addr("t2").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
