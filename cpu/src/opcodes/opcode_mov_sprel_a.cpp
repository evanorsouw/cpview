
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_mov_sprel_a(uint8_t opcode)
{
	return instruction(opcode, "MOV", operand::SPRelative, operand::A)
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2l")
		.nextStep()
		.func("a").alua("a").aluoe().addr("sp").addroff("tmp2l").buswr()
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");

}
