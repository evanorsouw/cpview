
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_dec_abs(uint8_t opcode)
{
	return instruction(opcode, "DEC", operand::Absolute, operand::None)
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2h")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2l")
		.nextStep()
		.addr("tmp2").addroff(0).busrd().clock("tmp1", "tmp2l")
		.nextStep()
		.alua("tmp2l").alub(-1).func("adc").carry(0).addr("tmp1").buswr().aluoe().clock("nz")//.flags("calc")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}

