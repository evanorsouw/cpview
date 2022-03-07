
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_dec_x(uint8_t opcode)
{
	return instruction(opcode, "DEC", operand::X, operand::None)
		.alua("x").alub(-1).func("adc").carry(0).aluoe().clock("x", "nz")//.flags("calc")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
