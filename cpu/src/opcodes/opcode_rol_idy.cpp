
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_rol_idy(uint8_t opcode)
{
	return instruction(opcode, "ROL", operand::IndexedY, operand::None)
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2h")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2l")
		.nextStep()
		.addr("tmp2").addroff("y").busrd().clock("tmp1", "tmp2l")
		.nextStep()
		.addr("tmp1").addroff("y").func("shl").alua("tmp2l").carry("flags").regin("alu").buswr().aluoe().clock("nz", "c")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
