
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_jir_abs(uint8_t opcode)
{
	return instruction(opcode, "JIR", operand::Absolute, operand::None)
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2h")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2l")
		.nextStep()
		.alua("pcl").func("a").aluoe().addr("sp").buswr().addrinc(-1).clock("sp")
		.nextStep()
		.alua("pch").func("a").aluoe().addr("sp").buswr().addrinc(-1).clock("sp")
		.nextStep()
		.alua("a").func("a").aluoe().addr("sp").buswr().addrinc(-1).clock("sp")
		.nextStep()
		.alua("x").func("a").aluoe().addr("sp").buswr().addrinc(-1).clock("sp")
		.nextStep()
		.alua("y").func("a").aluoe().addr("sp").buswr().addrinc(-1).clock("sp")
		.nextStep()
		.alua("flags").func("a").aluoe().addr("sp").buswr().addrinc(-1).clock("sp")
		.nextStep()
		.addr("tmp2").addroff(0).busrd().addrinc(1).clock("pc", "load");

}
