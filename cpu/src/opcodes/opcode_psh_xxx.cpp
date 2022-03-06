
#include "instruction.h"
#include "operand.h"

using namespace cpview;

static instruction opcode_psh_axy(uint8_t opcode, operand op, const char *regname)
{
	return instruction(opcode, "PSH", op, operand::None)
		.alua(regname).func("a").aluoe().addr("sp").buswr().addrinc(-1).clock("sp")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}

instruction opcode_psh_a(uint8_t opcode)
{
	return opcode_psh_axy(opcode, operand::A, "a");
}

instruction opcode_psh_x(uint8_t opcode)
{
	return opcode_psh_axy(opcode, operand::X, "x");
}

instruction opcode_psh_y(uint8_t opcode)
{
	return opcode_psh_axy(opcode, operand::Y, "y");
}

instruction opcode_psh_flags(uint8_t opcode)
{
	return opcode_psh_axy(opcode, operand::Flags, "flags");
}
