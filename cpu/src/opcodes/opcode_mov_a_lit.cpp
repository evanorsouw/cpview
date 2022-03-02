
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_mov_a_lit(uint8_t opcode)
{
    return instruction(opcode, "MOV", operand::A, operand::Literal)
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "a", "nz").flags("flags")
        .nextStep()
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
