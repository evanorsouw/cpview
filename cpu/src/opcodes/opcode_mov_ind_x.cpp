
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_mov_ind_x(uint8_t opcode)
{
    return instruction(opcode, "MOV", operand::Indirect, operand::X)
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "t2h")
        .nextStep()
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "t2l")
        .nextStep()
        .addr("t2").addroff(0).busrd().addrinc(1).clock("t1", "t2h")
        .nextStep()
        .addr("t1").addroff(0).busrd().clock("t2l")
        .nextStep()
        .func("a").alua("x").aluoe().addr("t2").addroff(0).buswr()
		.nextStep()
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
