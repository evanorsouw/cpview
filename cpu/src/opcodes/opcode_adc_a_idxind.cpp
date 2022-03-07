
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_adc_a_idxind(uint8_t opcode)
{
	return instruction(opcode, "ADC", operand::A, operand::IndexedXIndirect)
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2h")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2l")
		.nextStep()
		.addr("tmp2").addroff("x").busrd().addrinc(1).clock("tmp1", "tmp2h")
		.nextStep()
		.addr("tmp1").addroff("x").busrd().clock("tmp2l")
		.nextStep()
		.addr("tmp2").addroff(0).busrd()
		.func("adc").alua("a").alub("bus").carry("flags").regin("alu").clock("a", "nz", "c")//.flags("calc")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
