
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_rol_a(uint8_t opcode)
{
    return instruction(opcode, "ROL", operand::A, operand::None)
		.func("shl").alua("a").regin("alu").carry("flags").clock("a", "nz", "c")
        .nextStep()
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
