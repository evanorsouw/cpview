
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_adc_a_imm(uint8_t opcode)
{
    return instruction(opcode, "ADC", operand::A, operand::Immediate)
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc")
		.func("adc").alua("a").alub("bus").carry("flags").regin("alu").clock("a", "nz", "c")//.flags("calc")
        .nextStep()
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
