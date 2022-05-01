
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_res(uint8_t opcode)
{
	return instruction(opcode, "RES", operand::None, operand::None)
		.nextStep()
		.alub(0).func("B").aluoe().clock("NZ", "C", "i", "t2L", "t2H").clock("A", "X", "Y")
		.nextStep()
		.addr("t2").addrinc(0).clock("pc", "t1")
		.nextStep()
		.addr("t1").addrinc(-1).clock("sp")
		.nextStep()
		.addr("pc").addrinc(1).clock("pc")
		.nextStep()
		.addr("pc").addrinc(1).clock("pc")
		.nextStep()
		.addr("pc").addrinc(1).busrd().addroff(0).clock("pc", "t2h")
		.nextStep()
		.addr("pc").addrinc(1).busrd().addroff(0).clock("pc", "t2l")
		.nextStep()
		.addr("t2").addroff(0).busrd().addrinc(1).clock("pc", "load");
}

