
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_dep_idy(uint8_t opcode)
{
	return instruction(opcode, "DEP", operand::IndexedY, operand::None)
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "t2h")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "t2l")
		.nextStep()
		.addr("t2").addroff("y").addrinc(1).busrd().clock("t1", "t2h")
		.nextStep()
		.addr("t1").addroff("y").addrinc(0).busrd().clock("t1", "t2l")
		.nextStep()
		.addr("t2").addrinc(-1).t2("addr").clock("t2h", "t2l")
		.nextStep()
		.addr("t1").addroff("y").addrinc(-1).clock("t1").func("a").alua("t2l").aluoe().buswr()
		.nextStep()
		.addr("t1").addroff("y").func("a").alua("t2h").aluoe().buswr()
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
