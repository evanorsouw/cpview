
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_mov_y_lit(uint8_t opcode)
{
    return instruction(opcode, "MOV", operand::Y, operand::Immediate)
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "y", "nz").flags("calc")
        .nextStep()
        .addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
//
//; mov X, #xx
//; flags: NZ
//{ opcode = 10,
//  mnemonic = MOV,
//  operand1 = X,
//  operand2 = #<8>,
//  {
//    seladdr = pc,seladdroff = 0,busrd,
//    seladdrinc = 1,clkpc,
//    clkx,
//    selflags = flags,clknz
//  }, {
//    seladdr = pc,seladdroff = 0,busrd,
//    seladdrinc = 1,clkpc,
//    clkload
//  }
//}
