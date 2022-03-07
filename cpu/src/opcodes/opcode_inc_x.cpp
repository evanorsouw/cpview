
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_inc_x(uint8_t opcode)
{
	return instruction(opcode, "INC", operand::X, operand::None)
		.alua("x").alub(1).func("adc").carry(0).aluoe().clock("x", "nz")//.flags("calc")
		.nextStep()
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}

//; INC X
//; flags: NZ
//{ opcode = 02,
//  mnemonic = INC,
//  operand1 = X,
//  {
//	selalua = x,selalub = 1,func = adc,selcarry = 0,; alu = X + 1
//	aluoe,; alu = > bus
//	clkx,; bus->X
//	selflags = flags,clknz; bus->flags
//  }, {
//	seladdr = pc,seladdroff = 0,busrd,; bus = read@pc
//	seladdrinc = 1,clkpc,; pc + 1->pc
//	clkload; load new ucode address
//  }
//}
