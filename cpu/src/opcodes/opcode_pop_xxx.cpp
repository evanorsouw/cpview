
#include "instruction.h"
#include "operand.h"

using namespace cpview;

static instruction opcode_pop_axy(uint8_t opcode, operand op, const char* regname)
{
	return instruction(opcode, "POP", op, operand::None)
		.addr("sp").busrd().addroff(1).addrinc(1).func("b").alub("bus").regin("alu").clock("sp", regname, "nz")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}

instruction opcode_pop_a(uint8_t opcode)
{
	return opcode_pop_axy(opcode, operand::A, "a");
}

instruction opcode_pop_x(uint8_t opcode)
{
	return opcode_pop_axy(opcode, operand::X, "x");
}

instruction opcode_pop_y(uint8_t opcode)
{
	return opcode_pop_axy(opcode, operand::Y, "y");
}

instruction opcode_pop_flags(uint8_t opcode)
{
	return instruction(opcode, "POP", operand::Flags, operand::None)
		.addr("sp").busrd().addroff(1).addrinc(1).clock("sp", "c", "nz")//.flags("asis")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}

