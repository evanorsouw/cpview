
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_ror_idxind(uint8_t opcode)
{
	return instruction(opcode, "ROR", operand::IndexedXIndirect, operand::None)
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "t2h")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "t2l")
		.nextStep()
		.addr("t2").addroff("x").busrd().addrinc(1).clock("t1", "t2h")
		.nextStep()
		.addr("t1").addroff("x").busrd().clock("t2l")
		.nextStep()
		.addr("t2").addroff(0).busrd().clock("t1", "t2l")
		.nextStep()
		.func("shr").alua("t2l").carry("flags").regin("alu").aluoe().clock("nz", "c")
		.addr("t1").addroff(0).buswr()
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
