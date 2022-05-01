
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_dec_abs(uint8_t opcode)
{
	return instruction(opcode, "DEC", operand::Absolute, operand::None)
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "t2h")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "t2l")
		.nextStep()
		.addr("t2").addroff(0).busrd().clock("t1", "t2l")
		.nextStep()
		.alua("t2l").alub(-1).func("adc").carry(0).addr("t1").regin("alu").buswr().aluoe().clock("nz")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}

