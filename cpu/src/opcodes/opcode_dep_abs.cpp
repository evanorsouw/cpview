
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_dep_abs(uint8_t opcode)
{
	return instruction(opcode, "DEP", operand::Absolute, operand::None)
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2h")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2l")
		.nextStep()
		.addr("tmp2").addroff(0).addrinc(0).busrd().clock("tmp1", "tmp2h")
		.nextStep()
		.addr("tmp1").addroff(1).addrinc(0).busrd().clock("tmp1", "tmp2l")
		.nextStep()
		.addr("tmp2").addrinc(-1).t2("addr").clock("tmp2h", "tmp2l")
		.nextStep()
		.addr("tmp1").addrinc(1).clock("tmp1").func("a").alua("tmp2h").aluoe().buswr()
		.nextStep()
		.addr("tmp1").clock("tmp1").func("a").alua("tmp2l").aluoe().buswr()
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}