
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_rol_idy(uint8_t opcode)
{
	return instruction(opcode, "ROL", operand::IndexedY, operand::None)
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "t2h")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "t2l")
		.nextStep()
		.addr("t2").addroff("y").busrd().clock("t1", "t2l")
		.nextStep()
		.addr("t1").addroff("y").func("shl").alua("t2l").carry("flags").regin("alu").buswr().aluoe().clock("nz", "c")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
