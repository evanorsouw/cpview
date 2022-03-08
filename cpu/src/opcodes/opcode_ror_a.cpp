
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_ror_a(uint8_t opcode)
{
    return instruction(opcode, "ROR", operand::A, operand::None)
		.func("shr").alua("a").regin("alu").carry("flags").clock("a", "nz", "c")
        .nextStep()
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
