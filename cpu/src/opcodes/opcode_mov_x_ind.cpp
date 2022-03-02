
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_mov_x_ind(uint8_t opcode)
{
    return instruction(opcode, "MOV", operand::X, operand::Indirect)
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2h")
        .nextStep()
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2l")
        .nextStep()
        .addr("tmp2").addroff(0).busrd().addrinc(1).clock("tmp1", "tmp2h")
        .nextStep()
        .addr("tmp1").addroff(0).busrd().clock("tmp2l")
        .nextStep()
        .addr("tmp2").addroff(0).busrd().clock("x", "nz").flags("flags")
		.nextStep()
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}

//; mov X, [$<addr>] - load register X from indirect address $<addr>
//; flags: NZ
//{ opcode = 12,
//  mnemonic = MOV,
//  operand1 = X,
//  operand2 = [<16>],
//  {
//    seladdr = pc,seladdroff = 0,busrd,
//    seladdrinc = 1,clkpc,
//    clktmp2h
//  }, {
//    seladdr = pc,seladdroff = 0,busrd,
//    seladdrinc = 1,clkpc,
//    clktmp2l
//  }, {
//    seladdr = tmp2,seladdroff = 0,busrd,
//    seladdrinc = 1,clktmp1,
//    clktmp2h
//  }, {
//    seladdr = tmp1,seladdroff = 0,busrd,
//    clktmp2l
//  }, {
//    seladdr = tmp2,seladdroff = 0,busrd,
//    clkx,
//    selflags = flags,clknz
//  }, {
//    seladdr = pc,seladdroff = 0,busrd,
//    seladdrinc = 1,clkpc,
//    clkload
//  }
//}
