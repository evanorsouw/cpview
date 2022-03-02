
#include "instruction.h"
#include "operand.h"

using namespace cpview;

instruction opcode_nop(uint8_t opcode)
{
	return instruction(opcode, "NOP", operand::None, operand::None)
		.addr("pc").addroff(0).busrd().addrinc(1).clock("pc", "load");
}
//
//; NOP - no changes, just increment PC
//{ opcode = 01,
//  mnemonic = NOP,
//  {
//	seladdr = pc,seladdroff = 0,busrd,; bus = read@pc
//	seladdrinc = 1,clkpc,; pc + 1->pc
//	clkload; load new ucode address
//  }
//}
