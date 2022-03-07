
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_and_a_imm(uint8_t opcode)
{
    return instruction(opcode, "AND", operand::A, operand::Immediate)
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc")
		.func("and").alua("a").alub("bus").regin("alu").clock("a", "nz")//.flags("calc")
        .nextStep()
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
