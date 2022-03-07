
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_adc_a_idyind(uint8_t opcode)
{
	return instruction(opcode, "ADC", operand::A, operand::IndexedYIndirect)
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2h")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2l")
		.nextStep()
		.addr("tmp2").addroff("y").busrd().addrinc(1).clock("tmp1", "tmp2h")
		.nextStep()
		.addr("tmp1").addroff("y").busrd().clock("tmp2l")
		.nextStep()
		.addr("tmp2").addroff(0).busrd()
		.func("adc").alua("a").alub("bus").carry("flags").regin("alu").clock("a", "nz", "c")//.flags("calc")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
