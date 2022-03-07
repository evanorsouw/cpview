
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_or_a_imm(uint8_t opcode)
{
    return instruction(opcode, "OR", operand::A, operand::Immediate)
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc")
		.func("or").alua("a").alub("bus").regin("alu").clock("a", "nz")//.flags("calc")
        .nextStep()
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
