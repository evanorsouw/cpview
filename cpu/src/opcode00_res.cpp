
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode00_res()
{
	return instruction(0x00, "RES", operand::None, operand::None)
		.alub(0).func("B").aluoe().clock("NZ", "C", "TMP2L", "TMP2H", "X", "A")
		.nextStep()
		.addr("tmp2").addrinc(0).clock("pc", "TMP1")
		.nextStep()
		.addr("TMP1").addrinc(-1).clock("sp")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}

