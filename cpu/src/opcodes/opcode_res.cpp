
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_res(uint8_t opcode)
{
	return instruction(opcode, "RES", operand::None, operand::None)
		.nextStep()
		.alub(0).func("B").aluoe().clock("NZ", "C", "TMP2L", "TMP2H").clock("A", "X", "Y")//.flags("asis")
		.nextStep()
		.addr("tmp2").addrinc(0).clock("pc", "TMP1")
		.nextStep()
		.addr("TMP1").addrinc(-1).clock("sp")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}

