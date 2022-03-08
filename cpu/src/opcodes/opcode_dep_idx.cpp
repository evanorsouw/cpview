
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_dep_idx(uint8_t opcode)
{
	return instruction(opcode, "DEP", operand::IndexedX, operand::None)
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2h")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2l")
		.nextStep()
		.addr("tmp2").addroff("x").addrinc(1).busrd().clock("tmp1", "tmp2h")
		.nextStep()
		.addr("tmp1").addroff("x").addrinc(0).busrd().clock("tmp1", "tmp2l")
		.nextStep()
		.addr("tmp2").addrinc(-1).t2("addr").clock("tmp2h", "tmp2l")
		.nextStep()
		.addr("tmp1").addroff("x").addrinc(-1).clock("tmp1").func("a").alua("tmp2l").aluoe().buswr()
		.nextStep()
		.addr("tmp1").addroff("x").func("a").alua("tmp2h").aluoe().buswr()
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
