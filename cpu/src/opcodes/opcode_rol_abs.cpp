
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_rol_abs(uint8_t opcode)
{
	return instruction(opcode, "ROL", operand::Absolute, operand::None)
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2h")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2l")
		.nextStep()
		.addr("tmp2").addroff(0).busrd().clock("tmp1", "tmp2l")
		.nextStep()
		.alua("tmp2l").func("shl").carry("flags").addr("tmp1").regin("alu").buswr().aluoe().clock("nz", "c")
		.nextStep()
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
