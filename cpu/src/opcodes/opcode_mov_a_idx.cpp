
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_mov_a_idx(uint8_t opcode)
{
    return instruction(opcode, "MOV", operand::A, operand::Indexed)
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2h")
        .nextStep()
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2l")
	    .nextStep()
        .addr("tmp2").addroff("x").busrd().clock("a", "nz").flags("flags")
		.nextStep()
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}


//; mov X, $<addr> -load register X from address $<addr>
//; flags: NZ
//{
//  mnemonic = MOV,
//  operand1 = X,
//  operand2 = <16>,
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
//    clkx,
//    selflags = flags,clknz
//  }, {
//    seladdr = pc,seladdroff = 0,busrd,
//    seladdrinc = 1,clkpc,
//    clkload
//  }
//}
