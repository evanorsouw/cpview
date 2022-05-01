
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_rol_idyind(uint8_t opcode)
{
	return instruction(opcode, "ROL", operand::IndexedYIndirect, operand::None)
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "t2h")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "t2l")
		.nextStep()
		.addr("t2").addroff("y").busrd().addrinc(1).clock("t1", "t2h")
		.nextStep()
		.addr("t1").addroff("y").busrd().clock("t2l")
		.nextStep()
		.addr("t2").addroff(0).busrd().clock("t1", "t2l")
		.nextStep()
		.func("shl").alua("t2l").carry("flags").regin("alu").aluoe().clock("nz", "c")
		.addr("t1").addroff(0).buswr()
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
