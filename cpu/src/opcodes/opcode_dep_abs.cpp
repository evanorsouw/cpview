
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_dep_abs(uint8_t opcode)
{
	return instruction(opcode, "DEP", operand::Absolute, operand::None)
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2h")             // T1: xx xx T2: 10 xx
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2l")             // T1: xx xx T2: 10 00
		.nextStep()
		.addr("tmp2").addroff(0).addrinc(0).busrd().clock("tmp1", "tmp2h")         // T1: 10 00 T2: 12 00
		.nextStep()
		.addr("tmp1").addroff(1).addrinc(0).busrd().clock("tmp1", "tmp2l")         // T1: 10 00 T2: 12 34
		.nextStep()
		.addr("tmp2").addrinc(-1).t2("addr").clock("tmp2h", "tmp2l")				   // T1: 10 00 T2: 12 35
		.nextStep()
		.addr("tmp1").addrinc(1).clock("tmp1").func("a").alua("tmp2h").aluoe().buswr()     // T1: 10 00 T2: 12 35
		.nextStep()
		.addr("tmp1").clock("tmp1").func("a").alua("tmp2l").aluoe().buswr()                // T1: 10 00 T2: 12 35
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
