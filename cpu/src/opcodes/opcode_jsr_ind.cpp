
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_jsr_ind(uint8_t opcode)
{
	return instruction(opcode, "JSR", operand::Indirect, operand::None)
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2h")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2l")
		.nextStep()
		.addr("tmp2").addroff(0).busrd().addrinc(1).clock("tmp1", "tmp2h")
		.nextStep()
		.addr("tmp1").addroff(0).busrd().clock("tmp1", "tmp2l")
		.nextStep()
		.alua("pcl").func("a").aluoe().addr("sp").buswr().addrinc(-1).clock("sp")
		.nextStep()
		.alua("pch").func("a").aluoe().addr("sp").buswr().addrinc(-1).clock("sp")
		.nextStep()
		.addr("tmp2").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
