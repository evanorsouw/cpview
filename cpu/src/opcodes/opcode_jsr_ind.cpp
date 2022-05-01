
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_jsr_ind(uint8_t opcode)
{
	return instruction(opcode, "JSR", operand::Indirect, operand::None)
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "t2h")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "t2l")
		.nextStep()
		.addr("t2").addroff(0).busrd().addrinc(1).clock("t1", "t2h")
		.nextStep()
		.addr("t1").addroff(0).busrd().clock("t1", "t2l")
		.nextStep()
		.alua("pcl").func("a").aluoe().addr("sp").buswr().addrinc(-1).clock("sp")
		.nextStep()
		.alua("pch").func("a").aluoe().addr("sp").buswr().addrinc(-1).clock("sp")
		.nextStep()
		.addr("t2").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
