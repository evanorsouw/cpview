
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_rol_abs(uint8_t opcode)
{
	return instruction(opcode, "ROL", operand::Absolute, operand::None)
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "t2h")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "t2l")
		.nextStep()
		.addr("t2").addroff(0).busrd().clock("t1", "t2l")
		.nextStep()
		.addr("t1").addroff(0).buswr()
		.alua("t2l").func("shl").carry("flags").regin("alu").aluoe().clock("nz", "c")
		.nextStep()
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
