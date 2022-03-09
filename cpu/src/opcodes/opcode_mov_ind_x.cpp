
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_mov_ind_x(uint8_t opcode)
{
    return instruction(opcode, "MOV", operand::Indirect, operand::X)
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2h")
        .nextStep()
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2l")
        .nextStep()
        .addr("tmp2").addroff(0).busrd().addrinc(1).clock("tmp1", "tmp2h")
        .nextStep()
        .addr("tmp1").addroff(0).busrd().clock("tmp2l")
        .nextStep()
        .func("a").alua("x").aluoe().addr("tmp2").addroff(0).buswr()
		.nextStep()
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
