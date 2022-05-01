
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_dec_y(uint8_t opcode)
{
	return instruction(opcode, "DEC", operand::Y, operand::None) 
		.alua("y").alub(-1).func("adc").carry(0).aluoe().regin("alu").clock("y", "nz")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
