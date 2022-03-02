
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_inc_abs(uint8_t opcode)
{
	return instruction(opcode, "INC", operand::Absolute, operand::None)
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2h")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "tmp2l")
		.nextStep()
		.addr("tmp2").addroff(0).busrd().clock("tmp1", "tmp2l")
		.nextStep()
		.alua("tmp2l").alub(1).func("adc").carry(0).addr("tmp1").buswr().aluoe().flags("flags").clock("nz")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}


//; INC $xxyy
//; flags: NZ
//{ opcode = 04,
//  mnemonic = INC,
//  operand1 = <16>,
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
//    clktmp1,
//    clktmp2l
//  }, {
//    selalua = tmp2l,selalub = 1,func = adc,selcarry = 0,
//    seladdr = tmp1,buswr,aluoe,
//    selflags = flags,clknz
//  }, {
//    seladdr = pc,seladdroff = 0,busrd,
//    seladdrinc = 1,clkpc,
//    clkload
//  }
//}
