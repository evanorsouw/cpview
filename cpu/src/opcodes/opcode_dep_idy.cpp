
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_dep_idy(uint8_t opcode)
{
	return instruction(opcode, "DEP", operand::IndexedY, operand::None)
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2h")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2l")
		.nextStep()
		.addr("tmp2").addroff("y").addrinc(1).busrd().clock("tmp1", "tmp2h")
		.nextStep()
		.addr("tmp1").addroff("y").addrinc(0).busrd().clock("tmp1", "tmp2l")
		.nextStep()
		.addr("tmp2").addrinc(-1).t2("addr").clock("tmp2h", "tmp2l")
		.nextStep()
		.addr("tmp1").addroff("y").addrinc(-1).clock("tmp1").func("a").alua("tmp2l").aluoe().buswr()
		.nextStep()
		.addr("tmp1").addroff("y").func("a").alua("tmp2h").aluoe().buswr()
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
