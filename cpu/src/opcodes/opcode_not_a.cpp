
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_not_a(uint8_t opcode)
{
    return instruction(opcode, "NOT", operand::A, operand::None)
		.func("not").alua("a").regin("alu").clock("a", "nz")
        .nextStep()
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
