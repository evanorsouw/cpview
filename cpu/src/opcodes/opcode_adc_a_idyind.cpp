
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_adc_a_idyind(uint8_t opcode)
{
	return instruction(opcode, "ADC", operand::A, operand::IndexedYIndirect)
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "t2h")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "t2l")
		.nextStep()
		.addr("t2").addroff("y").busrd().addrinc(1).clock("t1", "t2h")
		.nextStep()
		.addr("t1").addroff("y").busrd().clock("t2l")
		.nextStep()
		.addr("t2").addroff(0).busrd()
		.func("adc").alua("a").alub("bus").carry("flags").regin("alu").clock("a", "nz", "c")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
