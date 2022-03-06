
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_mov_a_imm(uint8_t opcode)
{
    return instruction(opcode, "MOV", operand::A, operand::Immediate)
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "a", "nz").flags("calc")
        .nextStep()
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
