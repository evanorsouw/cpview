
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_mov_idyind_a(uint8_t opcode)
{
	return instruction(opcode, "MOV", operand::IndexedYIndirect, operand::A)
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "t2h")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "t2l")
		.nextStep()
		.addr("t2").busrd().addrinc(1).addroff("y").clock("t1", "t2h")
		.nextStep()
		.addr("t1").busrd().addroff("y").clock("t2l")
		.nextStep()
		.func("a").alua("a").aluoe().addr("t2").addroff(0).buswr()
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
